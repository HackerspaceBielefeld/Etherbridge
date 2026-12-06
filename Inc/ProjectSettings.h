/*
 * ProjectSettings.h
 *
 *  Created on: Jun 3, 2025
 *      Author: Fki
 */

#ifndef PROJECTSETTINGS_H_
#define PROJECTSETTINGS_H_

#include <cstdint>
#include "RS485.hpp"   // RS485Line::Parity/StopBits

#define ENABLE_DHCP

/****** IP Settings ******/
const bool DEFAULT_AUTO_IP = true;
#define DEFAULT_STATIC_IP \
  { 192, 168, 133, 254 }  // Default Static IP
#define DEFAULT_SUBMASK \
  { 255, 255, 255, 0 }  // Default Submask
#define DEFAULT_GATEWAY \
  { 192, 168, 133, 1 }  // Default Gateway
#define DEFAULT_DNS \
  { 192, 168, 133, 1 }  // Default DNS Server (only used if ENABLE_DHCP)

/****** TCP/UDP Settings ******/
const uint16_t DEFAULT_TCP_PORT = 502;     // Default Modbus TCP Port
const uint16_t DEFAULT_UDP_PORT = 502;     // Default Modbus UDP Port
const uint16_t DEFAULT_WEB_PORT = 80;      // Default WebUI Port
const bool DEFAULT_RTU_OVER_TCP = false;   // Default Modbus Mode (Modbus TCP or Modbus RTU over TCP)
const uint16_t DEFAULT_TCP_TIMEOUT = 600;  // Default Modbus TCP Idle Timeout

/****** RTU Settings ******/
const uint32_t DEFAULT_BAUDRATE = 115200;                         // Default RS485 baud rate (bit/s)
const RS485Line::Parity DEFAULT_PARITY = RS485Line::Parity::None;  // Default parity
const RS485Line::StopBits DEFAULT_STOP_BITS = RS485Line::StopBits::One;  // Default stop bits
const uint8_t DEFAULT_FRAME_DELAY = 0;              // Default delay (ms) after a received frame before the next request
                                                    // (the 3.5 character gap is already ensured by the end of frame detection)
const uint16_t DEFAULT_RESPONSE_TIMEPOUT = 500;  // Default Response Timeout (ms, from the end of the request)
const uint8_t DEFAULT_ATTEMPTS = 3;                 // Default Attempts
const uint16_t SCAN_TIMEOUT = 200;       // Timeout (ms) for Modbus scan requests

/****** ADVANCED SETTINGS ******/
const uint8_t MAX_QUEUE_REQUESTS = 10;      // max number of TCP or UDP requests stored in a queue
const uint16_t MAX_QUEUE_DATA = 254;     // total length of TCP or UDP requests stored in a queue (in bytes),
                                         // should be at least MODBUS_SIZE - 2 (CRC is not stored in queue)
const uint16_t MAX_SLAVES = 247;         // max number of Modbus slaves (Modbus supports up to 247 slaves, the rest is for reserved addresses)
const uint16_t MODBUS_SIZE = 256;        // maximum size of a MODBUS RTU frame incl slave address and CRC (determines size of various buffers)

const uint8_t MAX_RESPONSE_LEN = 16;        // Max length (bytes) of the Modbus response shown in WebUI

const uint16_t TCP_RETRANSMISSION_TIMEOUT = 50;  // W5500 retransmission timeout (ms, RTR), not blocking
const uint8_t TCP_RETRANSMISSION_COUNT = 3;      // W5500 retransmissions before TIMEOUT (RCR)
const uint8_t MODBUS_TCP_CONNECTIONS = 4;        // W5500 sockets for Modbus TCP (8 in total: DHCP and Modbus UDP use one each, the rest stays free for HTTP)
const uint32_t DHCP_TIMEOUT = 60000;             // Time (ms) without DHCP lease before the static IP is used (DHCP keeps trying)
const uint8_t SCAN_FUNCTION_FIRST = 0x03;   // Function code sent during Modbus RTU Scan request (first attempt)
const uint8_t SCAN_FUNCTION_SECOND = 0x04;  // Function code sent during Modbus RTU Scan request (second attempt)
const uint8_t SCAN_DATA_ADDRESS = 0x01;     // Data address sent during Modbus RTU Scan request (both attempts)
const uint16_t WEB_IDLE_TIMEOUT = 400;           // Time (ms) from last client data after which webserver TCP socket could be disconnected, non-blocking.
const uint16_t FETCH_INTERVAL = 2000;            // Fetch API interval (ms) for the Modbus Status webpage to renew data from JSON served by Arduino

#endif /* PROJECTSETTINGS_H_ */
