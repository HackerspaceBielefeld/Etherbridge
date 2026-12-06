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

extern uint32_t SYS_uid[3];

extern Spi::Channel<WzIfConfig::bus> wzChannel;
inline constexpr FastIo wzRstPin(BoardPins::Pin::W_RST_N);  // no storage, folded into each access

extern Spi::Channel<EepIfConfig::bus> eepIf;
extern Eeprom93LC86 eeprom;

extern RS485<ModbusConfig::usart, ModbusConfig::rxBufferSize> modbus;

void BRD_init(void);


#endif /* INC_BOARD_HPP_ */
