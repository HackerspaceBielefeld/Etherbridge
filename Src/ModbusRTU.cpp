/*
 * ModbusRTU.cpp
 *
 *  Created on: Jun 6, 2025
 *      Author: Fki
 */

#include "ModbusRTU.h"

#include <cstring>
#include "main.h"
#include "ModbusTCP.h"
#include "Board.hpp"
#include "ProjectSettings.h"
#include "crc.hpp"
#include "RS485.hpp"
#include "BoardConfig.hpp"
#include "MicroTimer.hpp"
#include "StatusLed.hpp"

namespace
{
enum state_t : uint8_t {
  IDLE,     // next request
  SENDING,  // waiting for the bus, then send
  DELAY,    // request is being sent
  WAITING   // response timeout running
};
state_t serialState = IDLE;

uint8_t txBuffer[MODBUS_SIZE];          // request incl. CRC, read by the USART interrupt while sending

constinit MicroTimer responseTimer;     // response timeout, started when the request has left
constinit MicroTimer turnaroundTimer;   // data.config.frameDelay after a received frame
}

/* *******************************************************************
   Modbus RTU functions

   startSerial()
   - configures the RS485 port from the configuration

   sendSerial()
   - sends Modbus RTU requests to HW serial port (RS485 interface)
   - sends Modbus TCP/UDP error messages in case Modbus RTU response timeouts

   recvSerial()
   - receives Modbus RTU replies
   - adjusts headers and forward messages as Modbus TCP/UDP or Modbus RTU over TCP/UDP

   ***************************************************************** */

void startSerial() {
  ModbusCrc::init();
  RS485Line::Config line{ data.config.baudrate, data.config.parity, data.config.stopBits };
  if (!RS485Line::valid(ModbusConfig::kernelFrequency, line)) {
    // The web page only stores valid settings; this covers a changed kernel clock.
    line = RS485Line::Config{ DEFAULT_BAUDRATE, DEFAULT_PARITY, DEFAULT_STOP_BITS };
    data.config.baudrate = line.baudrate;
    data.config.parity = line.parity;
    data.config.stopBits = line.stopBits;
  }
  modbus.init(ModbusConfig::kernelFrequency, line, RS485Line::modbusFrameGapBits(line));
}

void sendSerial() {
  if (rtuQueue.empty()) {
    return;
  }
  Request & req = rtuQueue.front();  // stays valid until deleteRequest()
  switch (serialState) {
    case IDLE:  // strictly in order of arrival
      serialState = SENDING;
      break;
    case SENDING:
      {
        if (!turnaroundTimer.isOver() || modbus.isBusy()) {
          return;  // delay after the last frame, or a frame is being received
        }
        const uint16_t len = req.header.msgLen;  // address + PDU, 2..254 (checkRequest)
        if (len < 2 || len + 2u > sizeof(txBuffer)) {
          deleteRequest();  // cannot happen, but never send a broken frame
          serialState = IDLE;
          break;
        }
        memcpy(txBuffer, req.frame, len);
        ModbusCrc::append(txBuffer, len);
        if (modbus.send(txBuffer, len + 2u) == SUCCESS) {
          statusLed.traffic();
          serialState = DELAY;
        }
      }
      break;
    case DELAY:  // wait until the request has left, then start the response timeout
      {
        if (!modbus.isTxDone()) {
          return;
        }
        req.header.atts++;
        uint32_t delay = data.config.serialTimeout;
        if (req.header.requestType & BROADCAST_REQUEST) delay = BROADCAST_DELAY;  // no response, only a pause
        responseTimer.sleep(delay * 1000UL);
        serialState = WAITING;
      }
      break;
    case WAITING:  // Deal with Serial timeouts (i.e. Modbus RTU timeouts)
      {
        if (!responseTimer.isOver()) {
          return;
        }
        if (req.header.requestType & BROADCAST_REQUEST) {  // one attempt, no response expected: done
          deleteRequest();
        } else if (req.header.atts >= data.config.serialAttempts) {
          // send modbus error 0x0B (Gateway Target Device Failed to Respond) - usually means that target device (address) is not present
          setSlaveStatus(req.frame[0], SLAVE_ERROR_0B, true);
          uint8_t MBAP[] = { req.header.tid[0],
                          req.header.tid[1],
                          0x00,
                          0x00,
                          0x00,
                          0x03 };
          uint8_t PDU[5] = { req.frame[0],
                          uint8_t(req.frame[1] + 0x80),
                          0x0B };
          ModbusCrc::append(PDU, 3);
          sendResponse(MBAP, PDU, 5);
          data.errorCnt[ERROR_TIMEOUT]++;
        } else {
          setSlaveStatus(req.frame[0], SLAVE_ERROR_0B_QUEUE, true);
          data.errorCnt[ERROR_TIMEOUT]++;
        }                 // if (myHeader.atts >= MAX_RETRY)
        serialState = IDLE;
      }
      break;
    default:
      serialState = IDLE;
      break;
  }
}

void recvSerial() {
  const size_t len = modbus.isRxAvail();
  if (len == 0) {
    return;
  }
  const uint8_t * serialIn = modbus.getRxBuffer();
  statusLed.traffic();  // every frame on the bus, also foreign or faulty ones
  turnaroundTimer.sleep(data.config.frameDelay * 1000UL);  // delay next serial write

  // Checks: 1) no character error, CRC; 2) a response is expected; 3) address and function code
  // of the first request in the queue. Anything else (late responses, noise, other masters) is
  // dropped and leaves the response timeout running.
  bool accepted = false;
  if (!modbus.rxFrameError() && ModbusCrc::check(serialIn, len) && serialState == WAITING
      && !rtuQueue.empty() && serialIn[0] == rtuQueue.front().frame[0]
      && (serialIn[1] & 0x7F) == rtuQueue.front().frame[1]) {
    const RequestHeader & myHeader = rtuQueue.front().header;
    if (serialIn[1] & 0x80) {
      setSlaveStatus(serialIn[0], SLAVE_ERROR_0X, true);
    } else {
      setSlaveStatus(serialIn[0], SLAVE_OK, true);
    }
    uint8_t MBAP[] = {
      myHeader.tid[0],
      myHeader.tid[1],
      0x00,
      0x00,
      highByte(len - 2),
      lowByte(len - 2)
    };

    sendResponse(MBAP, serialIn, static_cast<uint16_t>(len));
    serialState = IDLE;
    accepted = true;
  }
  if (!accepted) {
    data.errorCnt[ERROR_RTU]++;
  }

  modbus.freeRxBuffer();
}
