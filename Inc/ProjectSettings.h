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

/****** Firmware ******/
// Shown on the web page and stored in the image info (ImageInfo.hpp). Increment
// with every release: major.minor.patch, each 0..255.
const uint8_t FIRMWARE_VERSION_MAJOR = 1;
const uint8_t FIRMWARE_VERSION_MINOR = 0;
const uint8_t FIRMWARE_VERSION_PATCH = 0;
const uint16_t HARDWARE_ID = 1;              // board revision the firmware is built for; an update for another one is refused

/****** Firmware update (Ota.hpp) ******/
const uint32_t OTA_TRIAL_TIMEOUT = 300000;   // Time (ms) a new firmware has to be confirmed, otherwise the previous one is restored
const uint8_t OTA_TRIAL_BOOTS = 3;           // Starts of a new firmware without confirmation before the previous one is restored
const uint32_t WATCHDOG_TIMEOUT = 2000;      // Independent watchdog timeout (ms): reset if the main loop hangs

/****** IP Settings ******/
const bool DEFAULT_AUTO_IP = true;
#define DEFAULT_STATIC_IP \
  { 192, 168, 133, 254 }  // Default Static IP
#define DEFAULT_SUBMASK \
  { 255, 255, 255, 0 }  // Default Submask
#define DEFAULT_GATEWAY \
  { 192, 168, 133, 1 }  // Default Gateway
#define DEFAULT_DNS \
  { 192, 168, 133, 1 }  // Default DNS Server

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
const uint16_t DEFAULT_RESPONSE_TIMEOUT = 500;   // Default Response Timeout (ms, from the end of the request)
const uint8_t DEFAULT_ATTEMPTS = 3;                 // Default Attempts
const uint16_t BROADCAST_DELAY = 200;    // Pause (ms) after a broadcast (address 0, no response), typical turnaround delay 100..200 ms

/****** CAN Settings (cannelloni over UDP) ******/
const bool DEFAULT_CAN_ENABLE = false;
const bool DEFAULT_CAN_LISTEN_ONLY = false;
const uint32_t DEFAULT_CAN_BITRATE = 500000;  // bit/s
#define DEFAULT_CAN_REMOTE_IP   { 0, 0, 0, 0 }  // cannelloni peer (must be set before CAN can be enabled)
const uint16_t DEFAULT_CAN_PORT = 20000;      // cannelloni default, local and remote
const uint8_t DEFAULT_CAN_FLUSH_TIME = 2;     // ms

/****** ADVANCED SETTINGS ******/
const uint8_t MAX_QUEUE_REQUESTS = 10;      // slots of the request queue per bus (each holds a complete frame)
const uint8_t MAX_CLIENT_REQUESTS = 5;      // slots one client (TCP connection or UDP address/port) may hold:
                                            // half the queue, at most 2 clients per bus are expected
const uint16_t TCP_FRAME_TIMEOUT = 1000;    // Time (ms) a Modbus TCP frame may stay incomplete before the connection is closed
const uint16_t MAX_SLAVES = 247;         // max number of Modbus slaves (Modbus supports up to 247 slaves, the rest is for reserved addresses)
const uint16_t MODBUS_SIZE = 256;        // maximum size of a MODBUS RTU frame incl slave address and CRC (determines size of various buffers)

const uint16_t TCP_RETRANSMISSION_TIMEOUT = 50;  // W5500 retransmission timeout (ms, RTR), not blocking
const uint8_t TCP_RETRANSMISSION_COUNT = 3;      // W5500 retransmissions before TIMEOUT (RCR)
const uint8_t MODBUS_TCP_CONNECTIONS = 3;        // W5500 sockets for Modbus TCP (8 in total: DHCP, Modbus UDP and CAN use one each, HTTP two)
const uint32_t DHCP_TIMEOUT = 60000;             // Time (ms) without DHCP lease before the static IP is used (DHCP keeps trying)

#endif /* PROJECTSETTINGS_H_ */
