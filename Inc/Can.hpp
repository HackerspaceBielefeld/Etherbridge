/**
* @file     Can.hpp
* @brief    Classic CAN on FDCAN1 (RM0481 54): acceptance filters in hardware,
*           reception by interrupt into a ring buffer, transmission from a
*           ring buffer. Frames use the SocketCAN layout of the identifier
*           (flags in the top bits), as cannelloni sends them.
*
*           Kernel clock: HSE (25 MHz, RCC_CCIPR5.FDCANSEL). Bit rates whose bit
*           time is an integer number of 8..25 time quanta are possible
*           (10 kbit/s .. 1 Mbit/s, all with 25 tq, sample point 88 %).
*
*           Message RAM (fixed layout, RM0481 54.3.4, Figure 783): 28 standard
*           and 8 extended filter elements, Rx FIFO 0/1 with 3 elements each,
*           3 Tx buffers used as Tx FIFO. Only Rx FIFO 0 is used.
*
*           Bus-off: the controller is restarted at once, it rejoins after
*           128 x 11 recessive bits (ISO 11898-1).
*
* @author   Fki
* @date     07.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef CAN_HPP_
#define CAN_HPP_

#include <cstdint>

namespace Can
{

// SocketCAN identifier flags (linux/can.h)
constexpr uint32_t effFlag = 0x80000000u;      // extended (29 bit) identifier
constexpr uint32_t rtrFlag = 0x40000000u;      // remote frame
constexpr uint32_t errFlag = 0x20000000u;      // error frame (not sent on the bus)
constexpr uint32_t stdMask = 0x000007FFu;
constexpr uint32_t extMask = 0x1FFFFFFFu;

struct Frame
{
    uint32_t id;                // SocketCAN layout: identifier and flags
    uint8_t len;                // 0..8 (for remote frames the requested DLC)
    uint8_t data[8];
};

/// Acceptance filter element (RM0481 54.3.9 / 54.3.10).
struct Filter
{
    enum class Type : uint8_t
    {
        Mask = 0,               // id & id2 == id1 & id2 (id2 = mask)
        Range = 1,              // id1 <= id <= id2
        Dual = 2,               // id == id1 or id == id2
    };

    bool extended;
    Type type;
    bool reject;                // true: matching frames are dropped
    uint32_t id1;
    uint32_t id2;
};

constexpr uint8_t maxStdFilters = 28;
constexpr uint8_t maxExtFilters = 8;
constexpr uint8_t maxFilters = maxStdFilters + maxExtFilters;

/// Filter list and the rules for frames without a matching filter. The
/// hardware checks standard and extended filters in separate lists, each in
/// the order given here; the first match decides.
struct FilterSet
{
    bool rejectStd;             // standard frames matching no filter
    bool rejectExt;             // extended frames matching no filter
    bool rejectRemote;          // all remote frames, before the filters
    uint8_t count;
    Filter filters[maxFilters];
};

/// true if the filter is complete and valid (identifiers in range, range not
/// reversed).
bool valid(const Filter & f);

/// true if all filters are valid and fit the hardware lists.
bool valid(const FilterSet & set);

enum class State : uint8_t
{
    Stopped,
    Active,                     // error active
    Warning,                    // an error counter reached 96
    Passive,                    // error passive
    BusOff,
};

struct Stats
{
    uint32_t rxFrames;          // frames accepted by the filters
    uint32_t rxLost;            // lost: Rx FIFO or ring buffer overflow
    uint32_t txFrames;          // frames passed to the controller
    uint32_t txDropped;         // not sent: ring buffer full or listen-only
    uint32_t busOff;            // bus-off events
};

/// true if the bit rate can be set exactly.
bool bitrateValid(uint32_t bitrate);

/// Starts the controller. listenOnly: bus monitoring mode, neither
/// acknowledge nor transmission (RM0481 54.3.2). false: bit rate not possible
/// or filters invalid.
bool start(uint32_t bitrate, bool listenOnly, const FilterSet & filters);

/// Replaces the filters while running. The controller leaves the bus for
/// the reconfiguration (some microseconds). false if the filters are invalid.
bool setFilters(const FilterSet & filters);

/// Next received frame from the ring buffer. false if none.
bool receive(Frame & frame);

/// Queues a frame for transmission. false (and counted) if the ring buffer
/// is full, the controller is stopped or in listen-only mode.
bool send(const Frame & frame);

State state(void);
uint8_t txErrorCount(void);
uint8_t rxErrorCount(void);
const Stats & stats(void);
void resetStats(void);

/// FDCAN1 interrupt line 0.
void handler(void);

} // namespace Can

#endif /* CAN_HPP_ */
