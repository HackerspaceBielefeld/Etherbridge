/**
* @file     CanGateway.hpp
* @brief    CAN <-> Ethernet: frames of the CAN port in UDP datagrams in the
*           format of cannelloni (https://github.com/mguentner/cannelloni,
*           implemented from its format, no code taken over):
*
*             datagram: version (2) | op code (0 = data) | sequence number |
*                       number of frames (16 bit, big endian) | frames
*             frame:    identifier with SocketCAN flags (32 bit, big endian) |
*                       length | [flags, CAN FD only] | data (none for remote
*                       frames)
*
*           CAN -> UDP: received frames (after the acceptance filters, see
*           Can.hpp) are collected and sent to the configured peer when the
*           datagram is full or the oldest frame has waited canFlushTime.
*           UDP -> CAN: only datagrams from the peer's address are accepted.
*           CAN FD and error frames are dropped (classic CAN only).
*
*           Host side (Linux): cannelloni -I vcan0 -R <bridge IP> -t 1000
*
* @author   Fki
* @date     07.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef CANGATEWAY_HPP_
#define CANGATEWAY_HPP_

#include <cstdint>
#include "Can.hpp"

namespace CanGateway
{

struct Stats
{
    uint32_t datagramsIn;       // valid datagrams from the peer
    uint32_t datagramsOut;
    uint32_t invalid;           // wrong version / op code, truncated, too long
    uint32_t foreign;           // datagrams from another address (dropped)
    uint32_t unsupported;       // CAN FD, error or too long frames from the peer (dropped)
    uint32_t sendLost;          // received CAN frames lost because the datagram could not be sent
};

/// Loads the filters, starts the CAN controller and opens the UDP socket
/// (if enabled in data.config). Call after startEthernet().
void start(void);

/// Main loop.
void poll(void);

/// Current filters.
const Can::FilterSet & filters(void);

/// Stores the filters in the EEPROM and applies them at once (no restart).
/// false if they are invalid or the EEPROM write failed (then nothing is
/// applied).
bool setFilters(const Can::FilterSet & filters);

bool enabled(void);
const Stats & stats(void);
void resetStats(void);

} // namespace CanGateway

#endif /* CANGATEWAY_HPP_ */
