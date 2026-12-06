/*
 * main.h
 *
 *  Created on: Jun 5, 2025
 *      Author: Fki
 */

#ifndef MAIN_H_
#define MAIN_H_

#include "RequestFifo.hpp"
#include "ProjectSettings.h"
#include "Net/Address.hpp"
#include "Net/TcpServer.hpp"
#include "RS485.hpp"

typedef struct {
	uint8_t ip[4];
	uint8_t subnet[4];
	uint8_t gateway[4];
	uint8_t dns[4];
	bool enableDhcp;
	uint16_t tcpPort;
	uint16_t udpPort;
	uint16_t webPort;
	bool enableRtuOverTcp;
	uint16_t tcpTimeout;
	uint8_t frameDelay;       // ms after a received frame before the next request
	uint16_t serialTimeout;   // response timeout (ms), from the end of the request
	uint8_t serialAttempts;
	uint32_t baudrate;        // RS485 line (layout version 2)
	RS485Line::Parity parity;
	RS485Line::StopBits stopBits;
	// CAN gateway (layout version 4); the acceptance filters are in CanFilterStore
	bool canEnable;
	bool canListenOnly;       // bus monitoring: no acknowledge, no transmission
	uint32_t canBitrate;      // bit/s
	uint8_t canRemoteIp[4];   // cannelloni peer: frames are sent there, only its datagrams are accepted
	uint16_t canLocalPort;
	uint16_t canRemotePort;
	uint8_t canFlushTime;     // ms a received frame may wait for more frames before the datagram is sent
} config_t;

enum status_t : uint8_t {
	SLAVE_OK,              // Slave Responded
	SLAVE_ERROR_0X,        // Slave Responded with Error (Codes 1~8)
	SLAVE_ERROR_0A,        // Gateway Overloaded (Code 10)
	SLAVE_ERROR_0B,        // Slave Failed to Respond (Code 11)
	SLAVE_ERROR_0B_QUEUE,  // Slave Failed to Respond (Code 11) & is in Queue (not shown in web UI)
	ERROR_TIMEOUT,         // Response Timeout
	ERROR_RTU,             // Invalid RTU Response
	ERROR_TCP,             // Invalid TCP/UDP Request
	ERROR_LAST             // Number of status flags in this enum. Must be the last element within this enum!!
};

typedef struct {
	uint8_t mac[6];                 // MAC address (random on the first start, see loadConfig())
	config_t config;                // configuration values (EEPROM, see ConfigStore)
	uint32_t errorCnt[ERROR_LAST];  // Modbus counters since the start (web status page)
} data_t;

const config_t DEFAULT_CONFIG = {
	DEFAULT_STATIC_IP,
	DEFAULT_SUBMASK,
	DEFAULT_GATEWAY,
	DEFAULT_DNS,
	DEFAULT_AUTO_IP,
	DEFAULT_TCP_PORT,
	DEFAULT_UDP_PORT,
	DEFAULT_WEB_PORT,
	DEFAULT_RTU_OVER_TCP,
	DEFAULT_TCP_TIMEOUT,
	DEFAULT_FRAME_DELAY,
	DEFAULT_RESPONSE_TIMEOUT,
	DEFAULT_ATTEMPTS,
	DEFAULT_BAUDRATE,
	DEFAULT_PARITY,
	DEFAULT_STOP_BITS,
	DEFAULT_CAN_ENABLE,
	DEFAULT_CAN_LISTEN_ONLY,
	DEFAULT_CAN_BITRATE,
	DEFAULT_CAN_REMOTE_IP,
	DEFAULT_CAN_PORT,
	DEFAULT_CAN_PORT,
	DEFAULT_CAN_FLUSH_TIME,
};

extern data_t data;

extern uint8_t slaveStatus[SLAVE_ERROR_0B_QUEUE + 1][(MAX_SLAVES + 1 + 7) / 8];


extern RequestFifo<MAX_QUEUE_REQUESTS> rtuQueue;  // requests for the RS485 bus

#endif /* MAIN_H_ */
