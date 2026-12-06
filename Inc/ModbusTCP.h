/*
 * ModbusTCP.h
 *
 *  Created on: Jun 5, 2025
 *      Author: Fki
 */

#ifndef MODBUSTCP_H_
#define MODBUSTCP_H_

#include <cstdint>
#include "Net/Address.hpp"
#include "Net/Dhcp.hpp"
#include "Net/TcpServer.hpp"
#include "Net/UdpSocket.hpp"

#define PRIORITY_REQUEST 0x80   //B1000 0000  // Request to slave which is not "nonresponding"
#define SCAN_REQUEST 0x40       //B0100 0000      // Request triggered by slave scanner
#define UDP_REQUEST 0x20        //B0010 0000       // UDP request
#define TCP_REQUEST 0x08        //B0000 1000       // TCP request, the client is header_t::conn

extern Net::UdpSocket modbusUdp;
extern Net::TcpServer modbusTcp;
extern Net::Dhcp dhcp;

/// Resets and configures the W5500, starts DHCP (or applies the static IP),
/// Modbus UDP and Modbus TCP. Not blocking. false if the W5500 does not answer.
bool startEthernet();

/// Main loop: network events, DHCP and static fallback, Modbus TCP server
/// and received TCP requests.
void maintainEthernet();

void scanRequest();
void recvUdp();
uint8_t checkRequest(uint8_t inBuffer[], uint16_t msgLength, const Net::Ip4 & remoteIP, uint16_t remotePort,
                     uint8_t requestType, const Net::TcpServer::Connection & conn = {});
void setSlaveStatus(const uint8_t slave, uint8_t status, const bool value, const bool isScan);
bool getSlaveStatus(const uint8_t slave, const uint8_t status);
void sendResponse(const uint8_t MBAP[], const uint8_t PDU[], const uint16_t pduLength);
void deleteRequest();

#endif /* MODBUSTCP_H_ */
