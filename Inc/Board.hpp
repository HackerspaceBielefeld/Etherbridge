/*
 * Board.hpp
 *
 *  Created on: May 16, 2025
 *      Author: Fki
 */

#ifndef INC_BOARD_HPP_
#define INC_BOARD_HPP_

#include "Spi.hpp"
#include "RS485.hpp"
#include "Eeprom93LC86.hpp"
#include "BoardConfig.hpp"
#include "Net/Interface.hpp"

extern uint32_t SYS_uid[3];

extern Spi::Channel<WzIfConfig::bus> wzChannel;
inline constexpr FastIo wzRstPin(BoardPins::Pin::W_RST_N);  // no storage, folded into each access
inline constexpr FastIo wzIntPin(BoardPins::Pin::W_INT_N);  // INTn of the W5500, active low

// W5500 and network interface (Libs/Net), hardware access via Net::Hal in Board.cpp
extern const Net::W5500 wzChip;
extern Net::Interface net;

extern Spi::Channel<EepIfConfig::bus> eepIf;
extern Eeprom93LC86 eeprom;

extern RS485<ModbusConfig::usart, ModbusConfig::rxBufferSize> modbus;

void BRD_init(void);


#endif /* INC_BOARD_HPP_ */
