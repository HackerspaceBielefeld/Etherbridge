/*
 * ModbusRTU.h
 *
 *  Created on: Jun 6, 2025
 *      Author: Fki
 */

#ifndef MODBUSRTU_H_
#define MODBUSRTU_H_

#include <cstdint>

/// Configures the RS485 port from data.config (baud rate, parity, stop bits).
/// Invalid settings are replaced by the defaults. Call after the configuration
/// has been loaded.
void startSerial();

void sendSerial();
void recvSerial();

#endif /* MODBUSRTU_H_ */
