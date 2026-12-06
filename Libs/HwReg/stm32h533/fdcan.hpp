// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: FDCAN, FDCAN2 - FDCAN register blank and RAM

#ifndef HWREG_HW_FDCAN_HPP_
#define HWREG_HW_FDCAN_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Fdcan_enums
{
/// RXGFC.ANFE: Accept non-matching frames extended
enum class RXGFC_ANFE_E : uint32_t
{
    Fifo0 = 0,  ///< Accept in Rx FIFO 0
    Fifo1 = 1,  ///< Accept in Rx FIFO 1
    Reject = 2,  ///< Reject
};

/// RXGFC.ANFS: Accept Non-matching frames standard
enum class RXGFC_ANFS_E : uint32_t
{
    Fifo0 = 0,  ///< Accept in Rx FIFO 0
    Fifo1 = 1,  ///< Accept in Rx FIFO 1
    Reject = 2,  ///< Reject
};

/// TXBC.TFQM: Tx FIFO/queue mode
enum class TXBC_TFQM_E : uint32_t
{
    Fifo = 0,  ///< Tx FIFO operation
    Queue = 1,  ///< Tx queue operation.
};
} // namespace Fdcan_enums

template<uintptr_t Base>
struct Fdcan_
{
    /// FDCAN core release register
    struct CREL : hwreg::Reg<Base + 0x000u, 0x32141218u, hwreg::Access::ReadOnly>
    {
        /// 18
        struct DAY : hwreg::Field<CREL, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// 12
        struct MON : hwreg::Field<CREL, 0x0000ff00u, uint32_t, hwreg::Access::ReadOnly> {};

        /// 4
        struct YEAR : hwreg::Field<CREL, 0x000f0000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// 1
        struct SUBSTEP : hwreg::Field<CREL, 0x00f00000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// 2
        struct STEP : hwreg::Field<CREL, 0x0f000000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// 3
        struct REL : hwreg::Field<CREL, 0xf0000000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN endian register
    struct ENDN : hwreg::Reg<Base + 0x004u, 0x87654321u, hwreg::Access::ReadOnly>
    {
        /// Endianness test value
        struct ETV : hwreg::Field<ENDN, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN data bit timing and prescaler register
    struct DBTP : hwreg::Reg<Base + 0x00cu, 0x00000a33u, hwreg::Access::ReadWrite>
    {
        /// Synchronization jump width
        struct DSJW : hwreg::Field<DBTP, 0x0000000fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Data time segment after sample point
        struct DTSEG2 : hwreg::Field<DBTP, 0x000000f0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Data time segment before sample point
        struct DTSEG1 : hwreg::Field<DBTP, 0x00001f00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Data bit rate prescaler
        struct DBRP : hwreg::Field<DBTP, 0x001f0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Transceiver delay compensation
        struct TDC : hwreg::Field<DBTP, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TDC::val(true);
            static constexpr auto Clr = TDC::val(false);
        };
    };

    /// FDCAN test register
    struct TEST : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Loop back mode
        struct LBCK : hwreg::Field<TEST, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LBCK::val(true);
            static constexpr auto Clr = LBCK::val(false);
        };

        /// Control of transmit pin
        ///   0x0: Reset value, FDCANx_TX TX is controlled by the CAN core, updated at the end of the CAN bit time
        ///   0x1: Sample point can be monitored at pin FDCANx_TX
        ///   0x2: Dominant (0) level at pin FDCANx_TX
        ///   0x3: Recessive (1) at pin FDCANx_TX
        struct TX : hwreg::Field<TEST, 0x00000060u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Receive pin
        struct RX : hwreg::Field<TEST, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RX::is(true);
            static constexpr auto Clr = RX::is(false);
        };
    };

    /// FDCAN RAM watchdog register
    struct RWD : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Watchdog configuration
        struct WDC : hwreg::Field<RWD, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Watchdog value
        struct WDV : hwreg::Field<RWD, 0x0000ff00u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN CC control register
    struct CCCR : hwreg::Reg<Base + 0x018u, 0x00000001u, hwreg::Access::ReadWrite>
    {
        /// Initialization
        struct INIT : hwreg::Field<CCCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = INIT::val(true);
            static constexpr auto Clr = INIT::val(false);
        };

        /// Configuration change enable
        struct CCE : hwreg::Field<CCCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CCE::val(true);
            static constexpr auto Clr = CCE::val(false);
        };

        /// ASM restricted operation mode
        struct ASM : hwreg::Field<CCCR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ASM::val(true);
            static constexpr auto Clr = ASM::val(false);
        };

        /// Clock stop acknowledge
        struct CSA : hwreg::Field<CCCR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CSA::is(true);
            static constexpr auto Clr = CSA::is(false);
        };

        /// Clock stop request
        struct CSR : hwreg::Field<CCCR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSR::val(true);
            static constexpr auto Clr = CSR::val(false);
        };

        /// Bus monitoring mode
        struct MON : hwreg::Field<CCCR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MON::val(true);
            static constexpr auto Clr = MON::val(false);
        };

        /// Disable automatic retransmission
        struct DAR : hwreg::Field<CCCR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DAR::val(true);
            static constexpr auto Clr = DAR::val(false);
        };

        /// Test mode enable
        struct TEST : hwreg::Field<CCCR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEST::val(true);
            static constexpr auto Clr = TEST::val(false);
        };

        /// FD operation enable
        struct FDOE : hwreg::Field<CCCR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FDOE::val(true);
            static constexpr auto Clr = FDOE::val(false);
        };

        /// FDCAN bit rate switching
        struct BRSE : hwreg::Field<CCCR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BRSE::val(true);
            static constexpr auto Clr = BRSE::val(false);
        };

        /// Protocol exception handling disable
        struct PXHD : hwreg::Field<CCCR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PXHD::val(true);
            static constexpr auto Clr = PXHD::val(false);
        };

        /// Edge filtering during bus integration
        struct EFBI : hwreg::Field<CCCR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EFBI::val(true);
            static constexpr auto Clr = EFBI::val(false);
        };

        /// If this bit is set, the FDCAN pauses for two CAN bit times before starting the next transmission after successfully transmitting a frame.
        struct TXP : hwreg::Field<CCCR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXP::val(true);
            static constexpr auto Clr = TXP::val(false);
        };

        /// Non ISO operation
        struct NISO : hwreg::Field<CCCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NISO::val(true);
            static constexpr auto Clr = NISO::val(false);
        };
    };

    /// FDCAN nominal bit timing and prescaler register
    struct NBTP : hwreg::Reg<Base + 0x01cu, 0x06000a03u, hwreg::Access::ReadWrite>
    {
        /// Nominal time segment after the sample point in tq (PHASE_SEG2)
        struct NTSEG2 : hwreg::Field<NBTP, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};

        /// Nominal time segment before the sample point in tq (PROP_SEG + PHASE_SEG1)
        struct NTSEG1 : hwreg::Field<NBTP, 0x0000ff00u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<2, 256>, -1> {};

        /// Nominal bit rate prescaler: tq = value / fdcan_ker_ck (1..512)
        struct NBRP : hwreg::Field<NBTP, 0x01ff0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 512>, -1> {};

        /// Nominal resynchronization jump width in tq (1..128)
        struct NSJW : hwreg::Field<NBTP, 0xfe000000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};
    };

    /// FDCAN timestamp counter configuration register
    struct TSCC : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Timestamp select
        ///   0x0: Timestamp counter value always 0x0000
        ///   0x1: Timestamp counter value incremented according to TCP
        ///   0x2: External timestamp counter from TIM3 value (tim3_cnt[0:15])
        ///   0x3: Same as 00.
        struct TSS : hwreg::Field<TSCC, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Timestamp counter prescaler
        struct TCP : hwreg::Field<TSCC, 0x000f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN timestamp counter value register
    struct TSCV : hwreg::Reg<Base + 0x024u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Timestamp counter
        struct TSC : hwreg::Field<TSCV, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN timeout counter configuration register
    struct TOCC : hwreg::Reg<Base + 0x028u, 0xffff0000u, hwreg::Access::ReadWrite>
    {
        /// Timeout counter enable
        struct ETOC : hwreg::Field<TOCC, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETOC::val(true);
            static constexpr auto Clr = ETOC::val(false);
        };

        /// Timeout select
        ///   0x0: Continuous operation
        ///   0x1: Timeout controlled by Tx event FIFO
        ///   0x2: Timeout controlled by Rx FIFO 0
        ///   0x3: Timeout controlled by Rx FIFO 1
        struct TOS : hwreg::Field<TOCC, 0x00000006u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Timeout period
        struct TOP : hwreg::Field<TOCC, 0xffff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN timeout counter value register
    struct TOCV : hwreg::Reg<Base + 0x02cu, 0x0000ffffu, hwreg::Access::ReadWrite>
    {
        /// Timeout counter
        struct TOC : hwreg::Field<TOCV, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN error counter register
    struct ECR : hwreg::Reg<Base + 0x040u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Transmit error counter
        struct TEC : hwreg::Field<ECR, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Receive error counter
        struct REC : hwreg::Field<ECR, 0x00007f00u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Receive error passive
        struct RP : hwreg::Field<ECR, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RP::is(true);
            static constexpr auto Clr = RP::is(false);
        };

        /// CAN error logging
        struct CEL : hwreg::Field<ECR, 0x00ff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN protocol status register
    struct PSR : hwreg::Reg<Base + 0x044u, 0x00000707u, hwreg::Access::ReadWrite>
    {
        /// Last error code
        ///   0x0: No Error: No error occurred since LEC has been reset by successful reception or transmission.
        ///   0x1: Stuff Error: More than 5 equal bits in a sequence have occurred in a part of a received message where this is not allowed.
        ///   0x2: Form Error: A fixed format part of a received frame has the wrong format.
        ///   0x3: AckError: The message transmitted by the FDCAN was not acknowledged by another node.
        ///   0x4: Bit1Error: During the transmission of a message (with the exception of the arbitration field), the device wanted to send a recessive level (bit of logical value 1), but the monitored bus value was dominant.
        ///   0x5: Bit0Error: During the transmission of a message (or acknowledge bit, or active error flag, or overload flag), the device wanted to send a dominant level (data or identifier bit logical value 0), but the monitored bus value was recessive.
        ///   0x6: CRCError: The CRC check sum of a received message was incorrect.
        ///   0x7: NoChange: Any read access to the Protocol status register re-initializes the LEC to 7'.
        struct LEC : hwreg::Field<PSR, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Activity
        ///   0x0: Synchronizing: node is synchronizing on CAN communication.
        ///   0x1: Idle: node is neither receiver nor transmitter.
        ///   0x2: Receiver: node is operating as receiver.
        ///   0x3: Transmitter: node is operating as transmitter.
        struct ACT : hwreg::Field<PSR, 0x00000018u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Error passive
        struct EP : hwreg::Field<PSR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EP::is(true);
            static constexpr auto Clr = EP::is(false);
        };

        /// Warning Sstatus
        struct EW : hwreg::Field<PSR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EW::is(true);
            static constexpr auto Clr = EW::is(false);
        };

        /// Bus_Off status
        struct BO : hwreg::Field<PSR, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BO::is(true);
            static constexpr auto Clr = BO::is(false);
        };

        /// Data last error code
        struct DLEC : hwreg::Field<PSR, 0x00000700u, uint32_t, hwreg::Access::ReadWrite> {};

        /// ESI flag of last received FDCAN message
        struct RESI : hwreg::Field<PSR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RESI::val(true);
            static constexpr auto Clr = RESI::val(false);
        };

        /// BRS flag of last received FDCAN message
        struct RBRS : hwreg::Field<PSR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RBRS::val(true);
            static constexpr auto Clr = RBRS::val(false);
        };

        /// Received FDCAN message
        struct REDL : hwreg::Field<PSR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = REDL::val(true);
            static constexpr auto Clr = REDL::val(false);
        };

        /// Protocol exception event
        struct PXE : hwreg::Field<PSR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PXE::val(true);
            static constexpr auto Clr = PXE::val(false);
        };

        /// Transmitter delay compensation value
        struct TDCV : hwreg::Field<PSR, 0x007f0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN transmitter delay compensation register
    struct TDCR : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Transmitter delay compensation filter window length
        struct TDCF : hwreg::Field<TDCR, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Transmitter delay compensation offset
        struct TDCO : hwreg::Field<TDCR, 0x00007f00u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN interrupt register
    struct IR : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadWrite, true, 0x00000000u>
    {
        /// Rx FIFO 0 new message
        struct RF0N : hwreg::Field<IR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF0N::val(true);
            static constexpr auto Clr = RF0N::val(false);
        };

        /// Rx FIFO 0 full
        struct RF0F : hwreg::Field<IR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF0F::val(true);
            static constexpr auto Clr = RF0F::val(false);
        };

        /// Rx FIFO 0 message lost
        struct RF0L : hwreg::Field<IR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF0L::val(true);
            static constexpr auto Clr = RF0L::val(false);
        };

        /// Rx FIFO 1 new message
        struct RF1N : hwreg::Field<IR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF1N::val(true);
            static constexpr auto Clr = RF1N::val(false);
        };

        /// Rx FIFO 1 full
        struct RF1F : hwreg::Field<IR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF1F::val(true);
            static constexpr auto Clr = RF1F::val(false);
        };

        /// Rx FIFO 1 message lost
        struct RF1L : hwreg::Field<IR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF1L::val(true);
            static constexpr auto Clr = RF1L::val(false);
        };

        /// High-priority message
        struct HPM : hwreg::Field<IR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HPM::val(true);
            static constexpr auto Clr = HPM::val(false);
        };

        /// Transmission completed
        struct TC : hwreg::Field<IR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TC::val(true);
            static constexpr auto Clr = TC::val(false);
        };

        /// Transmission cancellation finished
        struct TCF : hwreg::Field<IR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCF::val(true);
            static constexpr auto Clr = TCF::val(false);
        };

        /// Tx FIFO empty
        struct TFE : hwreg::Field<IR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TFE::val(true);
            static constexpr auto Clr = TFE::val(false);
        };

        /// Tx event FIFO New Entry
        struct TEFN : hwreg::Field<IR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEFN::val(true);
            static constexpr auto Clr = TEFN::val(false);
        };

        /// Tx event FIFO full
        struct TEFF : hwreg::Field<IR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEFF::val(true);
            static constexpr auto Clr = TEFF::val(false);
        };

        /// Tx event FIFO element lost
        struct TEFL : hwreg::Field<IR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEFL::val(true);
            static constexpr auto Clr = TEFL::val(false);
        };

        /// Timestamp wraparound
        struct TSW : hwreg::Field<IR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TSW::val(true);
            static constexpr auto Clr = TSW::val(false);
        };

        /// Message RAM access failure
        struct MRAF : hwreg::Field<IR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MRAF::val(true);
            static constexpr auto Clr = MRAF::val(false);
        };

        /// Timeout occurred
        struct TOO : hwreg::Field<IR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TOO::val(true);
            static constexpr auto Clr = TOO::val(false);
        };

        /// Error logging overflow
        struct ELO : hwreg::Field<IR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ELO::val(true);
            static constexpr auto Clr = ELO::val(false);
        };

        /// Error passive
        struct EP : hwreg::Field<IR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EP::val(true);
            static constexpr auto Clr = EP::val(false);
        };

        /// Warning status
        struct EW : hwreg::Field<IR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EW::val(true);
            static constexpr auto Clr = EW::val(false);
        };

        /// Bus_Off status
        struct BO : hwreg::Field<IR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BO::val(true);
            static constexpr auto Clr = BO::val(false);
        };

        /// Watchdog interrupt
        struct WDI : hwreg::Field<IR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WDI::val(true);
            static constexpr auto Clr = WDI::val(false);
        };

        /// Protocol error in arbitration phase (nominal bit time is used)
        struct PEA : hwreg::Field<IR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PEA::val(true);
            static constexpr auto Clr = PEA::val(false);
        };

        /// Protocol error in data phase (data bit time is used)
        struct PED : hwreg::Field<IR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PED::val(true);
            static constexpr auto Clr = PED::val(false);
        };

        /// Access to reserved address
        struct ARA : hwreg::Field<IR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ARA::val(true);
            static constexpr auto Clr = ARA::val(false);
        };
    };

    /// FDCAN interrupt enable register
    struct IE : hwreg::Reg<Base + 0x054u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Rx FIFO 0 new message interrupt enable
        struct RF0NE : hwreg::Field<IE, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF0NE::val(true);
            static constexpr auto Clr = RF0NE::val(false);
        };

        /// Rx FIFO 0 full interrupt enable
        struct RF0FE : hwreg::Field<IE, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF0FE::val(true);
            static constexpr auto Clr = RF0FE::val(false);
        };

        /// Rx FIFO 0 message lost interrupt enable
        struct RF0LE : hwreg::Field<IE, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF0LE::val(true);
            static constexpr auto Clr = RF0LE::val(false);
        };

        /// Rx FIFO 1 new message interrupt enable
        struct RF1NE : hwreg::Field<IE, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF1NE::val(true);
            static constexpr auto Clr = RF1NE::val(false);
        };

        /// Rx FIFO 1 full interrupt enable
        struct RF1FE : hwreg::Field<IE, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF1FE::val(true);
            static constexpr auto Clr = RF1FE::val(false);
        };

        /// Rx FIFO 1 message lost interrupt enable
        struct RF1LE : hwreg::Field<IE, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RF1LE::val(true);
            static constexpr auto Clr = RF1LE::val(false);
        };

        /// High-priority message interrupt enable
        struct HPME : hwreg::Field<IE, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HPME::val(true);
            static constexpr auto Clr = HPME::val(false);
        };

        /// Transmission completed interrupt enable
        struct TCE : hwreg::Field<IE, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCE::val(true);
            static constexpr auto Clr = TCE::val(false);
        };

        /// Transmission cancellation finished interrupt enable
        struct TCFE : hwreg::Field<IE, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCFE::val(true);
            static constexpr auto Clr = TCFE::val(false);
        };

        /// Tx FIFO empty interrupt enable
        struct TFEE : hwreg::Field<IE, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TFEE::val(true);
            static constexpr auto Clr = TFEE::val(false);
        };

        /// Tx event FIFO new entry interrupt enable
        struct TEFNE : hwreg::Field<IE, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEFNE::val(true);
            static constexpr auto Clr = TEFNE::val(false);
        };

        /// Tx event FIFO full interrupt enable
        struct TEFFE : hwreg::Field<IE, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEFFE::val(true);
            static constexpr auto Clr = TEFFE::val(false);
        };

        /// Tx event FIFO element lost interrupt enable
        struct TEFLE : hwreg::Field<IE, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TEFLE::val(true);
            static constexpr auto Clr = TEFLE::val(false);
        };

        /// Timestamp wraparound interrupt enable
        struct TSWE : hwreg::Field<IE, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TSWE::val(true);
            static constexpr auto Clr = TSWE::val(false);
        };

        /// Message RAM access failure interrupt enable
        struct MRAFE : hwreg::Field<IE, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MRAFE::val(true);
            static constexpr auto Clr = MRAFE::val(false);
        };

        /// Timeout occurred interrupt enable
        struct TOOE : hwreg::Field<IE, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TOOE::val(true);
            static constexpr auto Clr = TOOE::val(false);
        };

        /// Error logging overflow interrupt enable
        struct ELOE : hwreg::Field<IE, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ELOE::val(true);
            static constexpr auto Clr = ELOE::val(false);
        };

        /// Error passive interrupt enable
        struct EPE : hwreg::Field<IE, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EPE::val(true);
            static constexpr auto Clr = EPE::val(false);
        };

        /// Warning status interrupt enable
        struct EWE : hwreg::Field<IE, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EWE::val(true);
            static constexpr auto Clr = EWE::val(false);
        };

        /// Bus_Off status
        struct BOE : hwreg::Field<IE, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BOE::val(true);
            static constexpr auto Clr = BOE::val(false);
        };

        /// Watchdog interrupt enable
        struct WDIE : hwreg::Field<IE, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WDIE::val(true);
            static constexpr auto Clr = WDIE::val(false);
        };

        /// Protocol error in arbitration phase enable
        struct PEAE : hwreg::Field<IE, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PEAE::val(true);
            static constexpr auto Clr = PEAE::val(false);
        };

        /// Protocol error in data phase enable
        struct PEDE : hwreg::Field<IE, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PEDE::val(true);
            static constexpr auto Clr = PEDE::val(false);
        };

        /// Access to reserved address enable
        struct ARAE : hwreg::Field<IE, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ARAE::val(true);
            static constexpr auto Clr = ARAE::val(false);
        };
    };

    /// FDCAN interrupt line select register
    struct ILS : hwreg::Reg<Base + 0x058u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// RX FIFO bit grouping the following interruption
        struct RXFIFO0 : hwreg::Field<ILS, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXFIFO0::val(true);
            static constexpr auto Clr = RXFIFO0::val(false);
        };

        /// RX FIFO bit grouping the following interruption
        struct RXFIFO1 : hwreg::Field<ILS, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXFIFO1::val(true);
            static constexpr auto Clr = RXFIFO1::val(false);
        };

        /// Status message bit grouping the following interruption
        struct SMSG : hwreg::Field<ILS, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SMSG::val(true);
            static constexpr auto Clr = SMSG::val(false);
        };

        /// Tx FIFO ERROR grouping the following interruption
        struct TFERR : hwreg::Field<ILS, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TFERR::val(true);
            static constexpr auto Clr = TFERR::val(false);
        };

        /// Interrupt regrouping the following interruption
        struct MISC : hwreg::Field<ILS, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MISC::val(true);
            static constexpr auto Clr = MISC::val(false);
        };

        /// Bit and line error grouping the following interruption
        struct BERR : hwreg::Field<ILS, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BERR::val(true);
            static constexpr auto Clr = BERR::val(false);
        };

        /// Protocol error grouping the following interruption
        struct PERR : hwreg::Field<ILS, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PERR::val(true);
            static constexpr auto Clr = PERR::val(false);
        };
    };

    /// FDCAN interrupt line enable register
    struct ILE : hwreg::Reg<Base + 0x05cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Enable interrupt line 0
        struct EINT0 : hwreg::Field<ILE, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EINT0::val(true);
            static constexpr auto Clr = EINT0::val(false);
        };

        /// Enable interrupt line 1
        struct EINT1 : hwreg::Field<ILE, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EINT1::val(true);
            static constexpr auto Clr = EINT1::val(false);
        };
    };

    /// FDCAN global filter configuration register
    struct RXGFC : hwreg::Reg<Base + 0x080u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Reject remote frames extended
        struct RRFE : hwreg::Field<RXGFC, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RRFE::val(true);
            static constexpr auto Clr = RRFE::val(false);
        };

        /// Reject remote frames standard
        struct RRFS : hwreg::Field<RXGFC, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RRFS::val(true);
            static constexpr auto Clr = RRFS::val(false);
        };

        /// Accept non-matching frames extended
        struct ANFE : hwreg::Field<RXGFC, 0x0000000cu, Fdcan_enums::RXGFC_ANFE_E, hwreg::Access::ReadWrite>
        {
            using E = Fdcan_enums::RXGFC_ANFE_E;
            static constexpr auto Fifo0 = ANFE::val(E::Fifo0);
            static constexpr auto Fifo1 = ANFE::val(E::Fifo1);
            static constexpr auto Reject = ANFE::val(E::Reject);
        };

        /// Accept Non-matching frames standard
        struct ANFS : hwreg::Field<RXGFC, 0x00000030u, Fdcan_enums::RXGFC_ANFS_E, hwreg::Access::ReadWrite>
        {
            using E = Fdcan_enums::RXGFC_ANFS_E;
            static constexpr auto Fifo0 = ANFS::val(E::Fifo0);
            static constexpr auto Fifo1 = ANFS::val(E::Fifo1);
            static constexpr auto Reject = ANFS::val(E::Reject);
        };

        /// FIFO 1 operation mode (overwrite or blocking)
        struct F1OM : hwreg::Field<RXGFC, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = F1OM::val(true);
            static constexpr auto Clr = F1OM::val(false);
        };

        /// FIFO 0 operation mode (overwrite or blocking)
        struct F0OM : hwreg::Field<RXGFC, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = F0OM::val(true);
            static constexpr auto Clr = F0OM::val(false);
        };

        /// List size standard
        ///   0x0: No standard message ID filter
        struct LSS : hwreg::Field<RXGFC, 0x001f0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<0, 28>> {};

        /// List size extended
        ///   0x0: No extended message ID filter
        struct LSE : hwreg::Field<RXGFC, 0x0f000000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<0, 8>> {};
    };

    /// FDCAN extended ID and mask register
    struct XIDAM : hwreg::Reg<Base + 0x084u, 0x1fffffffu, hwreg::Access::ReadWrite>
    {
        /// Extended ID mask
        struct EIDM : hwreg::Field<XIDAM, 0x1fffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN high-priority message status register
    struct HPMS : hwreg::Reg<Base + 0x088u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Buffer index
        struct BIDX : hwreg::Field<HPMS, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Message storage indicator
        ///   0x0: No FIFO selected
        ///   0x1: FIFO overrun
        ///   0x2: Message stored in FIFO 0
        ///   0x3: Message stored in FIFO 1
        struct MSI : hwreg::Field<HPMS, 0x000000c0u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Filter index
        struct FIDX : hwreg::Field<HPMS, 0x00001f00u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Filter list
        struct FLST : hwreg::Field<HPMS, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = FLST::is(true);
            static constexpr auto Clr = FLST::is(false);
        };
    };

    /// FDCAN Rx FIFO 0 status register
    struct RXF0S : hwreg::Reg<Base + 0x090u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Rx FIFO 0 fill level
        struct F0FL : hwreg::Field<RXF0S, 0x0000000fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Rx FIFO 0 get index
        struct F0GI : hwreg::Field<RXF0S, 0x00000300u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Rx FIFO 0 put index
        struct F0PI : hwreg::Field<RXF0S, 0x00030000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Rx FIFO 0 full
        struct F0F : hwreg::Field<RXF0S, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = F0F::is(true);
            static constexpr auto Clr = F0F::is(false);
        };

        /// Rx FIFO 0 message lost
        struct RF0L : hwreg::Field<RXF0S, 0x02000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RF0L::is(true);
            static constexpr auto Clr = RF0L::is(false);
        };
    };

    /// CAN Rx FIFO 0 acknowledge register
    struct RXF0A : hwreg::Reg<Base + 0x094u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Rx FIFO 0 acknowledge index
        struct F0AI : hwreg::Field<RXF0A, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN Rx FIFO 1 status register
    struct RXF1S : hwreg::Reg<Base + 0x098u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Rx FIFO 1 fill level
        struct F1FL : hwreg::Field<RXF1S, 0x0000000fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Rx FIFO 1 get index
        struct F1GI : hwreg::Field<RXF1S, 0x00000300u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Rx FIFO 1 put index
        struct F1PI : hwreg::Field<RXF1S, 0x00030000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Rx FIFO 1 full
        struct F1F : hwreg::Field<RXF1S, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = F1F::is(true);
            static constexpr auto Clr = F1F::is(false);
        };

        /// Rx FIFO 1 message lost
        struct RF1L : hwreg::Field<RXF1S, 0x02000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RF1L::is(true);
            static constexpr auto Clr = RF1L::is(false);
        };
    };

    /// FDCAN Rx FIFO 1 acknowledge register
    struct RXF1A : hwreg::Reg<Base + 0x09cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Rx FIFO 1 acknowledge index
        struct F1AI : hwreg::Field<RXF1A, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN Tx buffer configuration register
    struct TXBC : hwreg::Reg<Base + 0x0c0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Tx FIFO/queue mode
        struct TFQM : hwreg::Field<TXBC, 0x01000000u, Fdcan_enums::TXBC_TFQM_E, hwreg::Access::ReadWrite>
        {
            using E = Fdcan_enums::TXBC_TFQM_E;
            static constexpr auto Fifo = TFQM::val(E::Fifo);
            static constexpr auto Queue = TFQM::val(E::Queue);
        };
    };

    /// FDCAN Tx FIFO/queue status register
    struct TXFQS : hwreg::Reg<Base + 0x0c4u, 0x00000003u, hwreg::Access::ReadOnly>
    {
        /// Tx FIFO free level
        struct TFFL : hwreg::Field<TXFQS, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Tx FIFO get index
        struct TFGI : hwreg::Field<TXFQS, 0x00000300u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Tx FIFO/queue put index
        struct TFQPI : hwreg::Field<TXFQS, 0x00030000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Tx FIFO/queue full
        struct TFQF : hwreg::Field<TXFQS, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TFQF::is(true);
            static constexpr auto Clr = TFQF::is(false);
        };
    };

    /// FDCAN Tx buffer request pending register
    struct TXBRP : hwreg::Reg<Base + 0x0c8u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Transmission request pending
        ///   0x0: No transmission request pending
        ///   0x1: Transmission request pending
        struct TRP : hwreg::Field<TXBRP, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN Tx buffer add request register
    struct TXBAR : hwreg::Reg<Base + 0x0ccu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Add request
        ///   0x0: No transmission request added
        ///   0x1: Transmission requested added.
        struct AR : hwreg::Field<TXBAR, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN Tx buffer cancellation request register
    struct TXBCR : hwreg::Reg<Base + 0x0d0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Cancellation request
        ///   0x0: No cancellation pending
        ///   0x1: Cancellation pending
        struct CR : hwreg::Field<TXBCR, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN Tx buffer transmission occurred register
    struct TXBTO : hwreg::Reg<Base + 0x0d4u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Transmission occurred.
        ///   0x0: No transmission occurred
        ///   0x1: Transmission occurred
        struct TO : hwreg::Field<TXBTO, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN Tx buffer cancellation finished register
    struct TXBCF : hwreg::Reg<Base + 0x0d8u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Cancellation finished
        ///   0x0: No transmit buffer cancellation
        ///   0x1: Transmit buffer cancellation finished
        struct CF : hwreg::Field<TXBCF, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FDCAN Tx buffer transmission interrupt enable register
    struct TXBTIE : hwreg::Reg<Base + 0x0dcu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Transmission interrupt enable
        ///   0x0: Transmission interrupt disabled
        ///   0x1: Transmission interrupt enable
        struct TIE : hwreg::Field<TXBTIE, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN Tx buffer cancellation finished interrupt enable register
    struct TXBCIE : hwreg::Reg<Base + 0x0e0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Cancellation finished interrupt enable.
        ///   0x0: Cancellation finished interrupt disabled
        ///   0x1: Cancellation finished interrupt enabled
        struct CFIE : hwreg::Field<TXBCIE, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN Tx event FIFO status register
    struct TXEFS : hwreg::Reg<Base + 0x0e4u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Event FIFO fill level
        struct EFFL : hwreg::Field<TXEFS, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Event FIFO get index
        struct EFGI : hwreg::Field<TXEFS, 0x00000300u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Event FIFO put index
        struct EFPI : hwreg::Field<TXEFS, 0x00030000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Event FIFO full
        struct EFF : hwreg::Field<TXEFS, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EFF::is(true);
            static constexpr auto Clr = EFF::is(false);
        };

        /// Tx event FIFO element lost
        struct TEFL : hwreg::Field<TXEFS, 0x02000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TEFL::is(true);
            static constexpr auto Clr = TEFL::is(false);
        };
    };

    /// FDCAN Tx event FIFO acknowledge register
    struct TXEFA : hwreg::Reg<Base + 0x0e8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Event FIFO acknowledge index
        struct EFAI : hwreg::Field<TXEFA, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FDCAN CFG clock divider register
    struct CKDIV : hwreg::Reg<Base + 0x100u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// input clock divider
        ///   0x0: Divide by 1
        ///   0x1: Divide by 2
        ///   0x2: Divide by 4
        ///   0x3: Divide by 6
        ///   0x4: Divide by 8
        ///   0x5: Divide by 10
        ///   0x6: Divide by 12
        ///   0x7: Divide by 14
        ///   0x8: Divide by 16
        ///   0x9: Divide by 18
        ///   0xa: Divide by 20
        ///   0xb: Divide by 22
        ///   0xc: Divide by 24
        ///   0xd: Divide by 26
        ///   0xe: Divide by 28
        ///   0xf: Divide by 30
        struct PDIV : hwreg::Field<CKDIV, 0x0000000fu, uint32_t, hwreg::Access::ReadWrite> {};
    };
};
} // namespace detail

/// FDCAN: FDCAN register blank and RAM
using fdcan1 = detail::Fdcan_<hwreg::secure ? 0x5000a400u : 0x4000a400u>;
/// FDCAN2: FDCAN register blank and RAM
using fdcan2 = detail::Fdcan_<hwreg::secure ? 0x5000a800u : 0x4000a800u>;

} // namespace hw

#endif /* HWREG_HW_FDCAN_HPP_ */
