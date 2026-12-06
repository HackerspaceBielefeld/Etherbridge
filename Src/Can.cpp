/**
* @file     Can.cpp
* @brief    Classic CAN on FDCAN1, see Can.hpp.
*
* @author   Fki
* @date     07.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Can.hpp"

#include <cstring>
#include "stm32h5xx.h"
#include "HwReg/stm32h533/fdcan.hpp"
#include "Nvic.hpp"

namespace Can
{

namespace
{
using fdcan = hw::fdcan1;

constexpr uint32_t kernelClock = 25'000'000;   // HSE, RCC_CCIPR5.FDCANSEL = HSE (Board.cpp)
constexpr uint32_t maxBitrate = 1'000'000;     // classic CAN

// Message RAM of FDCAN1 (RM0481 2.3 memory map: SRAMCAN at 0x4000AC00;
// 54.3.4 Figure 783: fixed layout, 0x350 bytes per instance)
constexpr uint32_t ramBase = 0x4000AC00u;
constexpr uint32_t ramSize = 0x350u;
constexpr uint32_t stdFilterOffset = 0x000u;   // 28 x 1 word
constexpr uint32_t extFilterOffset = 0x070u;   // 8 x 2 words
constexpr uint32_t rxFifo0Offset = 0x0B0u;     // 3 x 18 words
constexpr uint32_t txBufferOffset = 0x278u;    // 3 x 18 words
constexpr uint32_t elementSize = 72u;          // Rx/Tx element: 2 header words + 64 data bytes

volatile uint32_t * ram(uint32_t offset)
{
    return reinterpret_cast<volatile uint32_t *>(ramBase + offset);
}

// Element bits (RM0481 54.3.6 / 54.3.7)
constexpr uint32_t xtdBit = 1u << 30;
constexpr uint32_t rtrBit = 1u << 29;
constexpr uint32_t dlcPos = 16;

/// Lock-free ring buffer, one producer and one consumer (main loop and
/// interrupt). N must be a power of two.
template<uint32_t N>
class Ring
{
public:
    bool push(const Frame & f)
    {
        const uint32_t h = head;
        if(h - tail == N)
        {
            return false;
        }
        buf[h % N] = f;
        __DMB();                    // contents before the index
        head = h + 1;
        return true;
    }

    bool pop(Frame & f)
    {
        const uint32_t t = tail;
        if(head == t)
        {
            return false;
        }
        __DMB();
        f = buf[t % N];
        __DMB();
        tail = t + 1;
        return true;
    }

    bool empty(void) const { return head == tail; }
    const Frame & front(void) const { return buf[tail % N]; }
    void drop(void) { tail = tail + 1; }
    void clear(void) { tail = head; }

private:
    static_assert((N & (N - 1)) == 0, "ring size must be a power of two");
    Frame buf[N] = {};
    volatile uint32_t head = 0;
    volatile uint32_t tail = 0;
};

constinit Ring<64> rxRing;          // interrupt -> main loop (.bss)
constinit Ring<64> txRing;          // main loop -> interrupt
constinit Stats counters = {};
bool running = false;
bool monitoring = false;

struct Timing
{
    uint32_t prescaler;
    uint32_t seg1;                  // tq before the sample point (without SYNC_SEG)
    uint32_t seg2;                  // tq after the sample point
};

/// Prescaler and segments for an exact bit rate: as many time quanta as
/// possible (8..25), sample point near 87.5 % (CiA 301 recommendation).
bool timingFor(uint32_t bitrate, Timing & t)
{
    if(bitrate == 0 || bitrate > maxBitrate)
    {
        return false;
    }
    for(uint32_t tq = 25; tq >= 8; tq--)
    {
        const uint32_t div = bitrate * tq;
        if(kernelClock % div != 0 || kernelClock / div > 512)
        {
            continue;
        }
        const uint32_t sample = (tq * 7 + 4) / 8;      // tq up to the sample point, SYNC_SEG included
        t = Timing{kernelClock / div, sample - 1, tq - sample};
        return true;
    }
    return false;
}

void enterInit(void)
{
    hwreg::modify(fdcan::CCCR::INIT::Set);
    hwreg::waitUntil(fdcan::CCCR::INIT::Set);  // clock domain crossing (RM0481 54.4.6)
    hwreg::modify(fdcan::CCCR::CCE::Set);
}

void leaveInit(void)
{
    hwreg::modify(fdcan::CCCR::INIT::Clr);      // CCE is cleared with it
    hwreg::waitUntil(fdcan::CCCR::INIT::Clr);
}

uint32_t stdElement(const Filter & f)
{
    // SFT: 00 range, 01 dual, 10 classic (mask); SFEC: 001 Rx FIFO 0, 011 reject
    const uint32_t sft = f.type == Filter::Type::Range ? 0u : f.type == Filter::Type::Dual ? 1u : 2u;
    const uint32_t sfec = f.reject ? 3u : 1u;
    return (sft << 30) | (sfec << 27) | ((f.id1 & stdMask) << 16) | (f.id2 & stdMask);
}

void extElement(const Filter & f, uint32_t & f0, uint32_t & f1)
{
    // EFT: 11 range without XIDAM, 01 dual, 10 classic (mask); EFEC as SFEC
    const uint32_t eft = f.type == Filter::Type::Range ? 3u : f.type == Filter::Type::Dual ? 1u : 2u;
    const uint32_t efec = f.reject ? 3u : 1u;
    f0 = (efec << 29) | (f.id1 & extMask);
    f1 = (eft << 30) | (f.id2 & extMask);
}

/// Writes filter elements and global filter configuration. INIT and CCE set.
void writeFilters(const FilterSet & set)
{
    uint32_t nStd = 0;
    uint32_t nExt = 0;
    for(uint8_t i = 0; i < set.count; i++)
    {
        const Filter & f = set.filters[i];
        if(f.extended)
        {
            uint32_t f0, f1;
            extElement(f, f0, f1);
            ram(extFilterOffset + nExt * 8)[0] = f0;
            ram(extFilterOffset + nExt * 8)[1] = f1;
            nExt++;
        }
        else
        {
            *ram(stdFilterOffset + nStd * 4) = stdElement(f);
            nStd++;
        }
    }

    using Anfs = fdcan::RXGFC::ANFS::E;
    using Anfe = fdcan::RXGFC::ANFE::E;
    hwreg::write(fdcan::RXGFC::LSS::valUnchecked(nStd)
               | fdcan::RXGFC::LSE::valUnchecked(nExt)
               | fdcan::RXGFC::ANFS::valUnchecked(set.rejectStd ? Anfs::Reject : Anfs::Fifo0)
               | fdcan::RXGFC::ANFE::valUnchecked(set.rejectExt ? Anfe::Reject : Anfe::Fifo0)
               | fdcan::RXGFC::RRFS::valUnchecked(set.rejectRemote)
               | fdcan::RXGFC::RRFE::valUnchecked(set.rejectRemote));     // FIFO 0 blocking: overflow = lost (RF0L)
}

/// Rx FIFO 0 -> ring buffer. Fill level and get index are read once, the
/// elements read are acknowledged together (RM0481 54.4.23); frames arriving
/// meanwhile set RF0N again.
void drainRx(void)
{
    const uint32_t count = fdcan::RXF0S::F0FL::read();
    const uint32_t first = fdcan::RXF0S::F0GI::read();
    for(uint32_t k = 0; k < count; k++)
    {
        const uint32_t index = (first + k) % 3u;      // 3 elements per Rx FIFO
        const volatile uint32_t * e = ram(rxFifo0Offset + index * elementSize);
        const uint32_t r0 = e[0];
        const uint32_t r1 = e[1];

        Frame f;
        f.id = (r0 & xtdBit) ? ((r0 & extMask) | effFlag) : ((r0 >> 18) & stdMask);
        if(r0 & rtrBit)
        {
            f.id |= rtrFlag;
        }
        const uint32_t dlc = (r1 >> dlcPos) & 0x0Fu;
        f.len = static_cast<uint8_t>(dlc > 8 ? 8 : dlc);  // classic CAN: 9..15 mean 8 bytes
        const uint32_t d0 = e[2];
        const uint32_t d1 = e[3];
        std::memcpy(&f.data[0], &d0, 4);
        std::memcpy(&f.data[4], &d1, 4);

        if(rxRing.push(f))
        {
            counters.rxFrames++;
        }
        else
        {
            counters.rxLost++;
        }
    }
    if(count > 0)
    {
        hwreg::write(fdcan::RXF0A::F0AI::valUnchecked((first + count - 1) % 3u));
    }
}

/// Ring buffer -> Tx FIFO, as long as it has free elements.
void fillTx(void)
{
    Frame f;
    while(!fdcan::TXFQS::TFQF::read() && txRing.pop(f))
    {
        const uint32_t index = fdcan::TXFQS::TFQPI::read();
        volatile uint32_t * e = ram(txBufferOffset + index * elementSize);
        e[0] = ((f.id & effFlag) ? (xtdBit | (f.id & extMask)) : ((f.id & stdMask) << 18))
             | ((f.id & rtrFlag) ? rtrBit : 0u);
        e[1] = static_cast<uint32_t>(f.len) << dlcPos;  // classic format, no Tx event
        uint32_t d0, d1;
        std::memcpy(&d0, &f.data[0], 4);
        std::memcpy(&d1, &f.data[4], 4);
        e[2] = d0;
        e[3] = d1;
        hwreg::write(fdcan::TXBAR::AR::valUnchecked(1u << index));
        counters.txFrames++;
    }
}
} // namespace

bool valid(const Filter & f)
{
    const uint32_t max = f.extended ? extMask : stdMask;
    if(f.id1 > max || f.id2 > max)
    {
        return false;
    }
    return f.type != Filter::Type::Range || f.id1 <= f.id2;
}

bool valid(const FilterSet & set)
{
    if(set.count > maxFilters)
    {
        return false;
    }
    uint32_t nStd = 0;
    uint32_t nExt = 0;
    for(uint8_t i = 0; i < set.count; i++)
    {
        const Filter & f = set.filters[i];
        if(!valid(f) || static_cast<uint8_t>(f.type) > static_cast<uint8_t>(Filter::Type::Dual))
        {
            return false;
        }
        (f.extended ? nExt : nStd)++;
    }
    return nStd <= maxStdFilters && nExt <= maxExtFilters;
}

bool bitrateValid(uint32_t bitrate)
{
    Timing t;
    return timingFor(bitrate, t);
}

bool start(uint32_t bitrate, bool listenOnly, const FilterSet & filters)
{
    Timing t;
    if(!timingFor(bitrate, t) || !valid(filters))
    {
        return false;
    }
    Nvic::disable<FDCAN1_IT0_IRQn>();
    running = false;

    enterInit();
    // Classic CAN, automatic retransmission, no test mode (RM0481 54.4.6)
    hwreg::modify(fdcan::CCCR::FDOE::Clr, fdcan::CCCR::BRSE::Clr, fdcan::CCCR::DAR::Clr, fdcan::CCCR::TEST::Clr,
                  fdcan::CCCR::ASM::Clr, fdcan::CCCR::MON::valUnchecked(listenOnly));
    hwreg::write(fdcan::NBTP::NBRP::valUnchecked(t.prescaler)
               | fdcan::NBTP::NTSEG1::valUnchecked(t.seg1)
               | fdcan::NBTP::NTSEG2::valUnchecked(t.seg2)
               | fdcan::NBTP::NSJW::valUnchecked(t.seg2));

    // The message RAM is not initialised by a reset.
    for(uint32_t offset = 0; offset < ramSize; offset += 4)
    {
        *ram(offset) = 0;
    }
    writeFilters(filters);
    hwreg::write(fdcan::TXBC::TFQM::Fifo);

    // Interrupt line 0: new message, message lost, transmission completed, bus-off
    hwreg::write(fdcan::IE::RF0NE::Set | fdcan::IE::RF0LE::Set | fdcan::IE::TCE::Set | fdcan::IE::BOE::Set);
    hwreg::write(fdcan::TXBTIE::TIE::val(7));
    fdcan::ILS::writeRaw(0);                    // all interrupt groups on line 0
    hwreg::write(fdcan::ILE::EINT0::Set);
    fdcan::IR::writeRaw(0xFFFFFFFFu);           // clear old flags (rc_w1)

    rxRing.clear();
    txRing.clear();
    monitoring = listenOnly;
    leaveInit();
    running = true;

    Nvic::clearPending<FDCAN1_IT0_IRQn>();
    Nvic::enable<FDCAN1_IT0_IRQn>();
    return true;
}

bool setFilters(const FilterSet & filters)
{
    if(!valid(filters))
    {
        return false;
    }
    if(!running)
    {
        return true;                // applied by start()
    }
    Nvic::disable<FDCAN1_IT0_IRQn>();
    enterInit();
    writeFilters(filters);
    leaveInit();
    Nvic::enable<FDCAN1_IT0_IRQn>();
    return true;
}

bool receive(Frame & frame)
{
    return rxRing.pop(frame);
}

bool send(const Frame & frame)
{
    if(!running || monitoring || !txRing.push(frame))
    {
        counters.txDropped++;
        return false;
    }
    Nvic::setPending<FDCAN1_IT0_IRQn>();       // fillTx() runs in the interrupt only
    return true;
}

State state(void)
{
    if(!running)
    {
        return State::Stopped;
    }
    if(fdcan::PSR::BO::read())
    {
        return State::BusOff;
    }
    if(fdcan::PSR::EP::read())
    {
        return State::Passive;
    }
    return fdcan::PSR::EW::read() ? State::Warning : State::Active;
}

uint8_t txErrorCount(void)
{
    return static_cast<uint8_t>(fdcan::ECR::TEC::read());
}

uint8_t rxErrorCount(void)
{
    return static_cast<uint8_t>(fdcan::ECR::REC::read());
}

const Stats & stats(void)
{
    return counters;
}

void resetStats(void)
{
    counters = Stats{};
}

void handler(void)
{
    using ir_ = fdcan::IR;
    constexpr uint32_t handled = ir_::BO::mask | ir_::TC::mask | ir_::RF0L::mask | ir_::RF0N::mask;
    const uint32_t ir = ir_::readRaw() & handled;
    ir_::writeRaw(ir);                          // rc_w1: clears exactly these flags

    if(ir & ir_::RF0L::mask)                    // Rx FIFO 0 was full
    {
        counters.rxLost++;
    }
    drainRx();

    if((ir & ir_::BO::mask) && fdcan::PSR::BO::read())
    {
        // Bus-off sets INIT. Clearing it starts the recovery (128 x 11
        // recessive bits); in INIT the controller would never recover
        // (RM0481 54.3.4).
        counters.busOff++;
        hwreg::modify(fdcan::CCCR::INIT::Clr);
    }

    fillTx();
}

} // namespace Can
