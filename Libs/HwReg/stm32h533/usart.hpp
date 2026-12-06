// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: USART, USART2, USART3, UART4, UART5, USART6 - USART address block description

#ifndef HWREG_HW_USART_HPP_
#define HWREG_HW_USART_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Usart_enums
{
/// CR2.STOP: stop bits
enum class CR2_STOP_E : uint32_t
{
    One = 0,  ///< 1 stop bit
    Half = 1,  ///< 0.
    Two = 2,  ///< 2 stop bits
    OneAndHalf = 3,  ///< 1.
};

/// CR3.RXFTCFG: Receive FIFO threshold configuration
enum class CR3_RXFTCFG_E : uint32_t
{
    Eighth = 0,  ///< Receive FIFO reaches 1/8 of its depth
    Quarter = 1,  ///< Receive FIFO reaches 1/4 of its depth
    Half = 2,  ///< Receive FIFO reaches 1/2 of its depth
    ThreeQuarters = 3,  ///< Receive FIFO reaches 3/4 of its depth
    SevenEighths = 4,  ///< Receive FIFO reaches 7/8 of its depth
    Full = 5,  ///< Receive FIFO becomes full
};

/// CR3.TXFTCFG: TXFIFO threshold configuration
enum class CR3_TXFTCFG_E : uint32_t
{
    Eighth = 0,  ///< TXFIFO reaches 1/8 of its depth
    Quarter = 1,  ///< TXFIFO reaches 1/4 of its depth
    Half = 2,  ///< TXFIFO reaches 1/2 of its depth
    ThreeQuarters = 3,  ///< TXFIFO reaches 3/4 of its depth
    SevenEighths = 4,  ///< TXFIFO reaches 7/8 of its depth
    Empty = 5,  ///< TXFIFO becomes empty
};

/// PRESC.PRESCALER: Clock prescaler
enum class PRESC_PRESCALER_E : uint32_t
{
    Div1 = 0,  ///< input clock not divided
    Div2 = 1,  ///< input clock divided by 2
    Div4 = 2,  ///< input clock divided by 4
    Div6 = 3,  ///< input clock divided by 6
    Div8 = 4,  ///< input clock divided by 8
    Div10 = 5,  ///< input clock divided by 10
    Div12 = 6,  ///< input clock divided by 12
    Div16 = 7,  ///< input clock divided by 16
    Div32 = 8,  ///< input clock divided by 32
    Div64 = 9,  ///< input clock divided by 64
    Div128 = 10,  ///< input clock divided by 128
    Div256 = 11,  ///< input clock divided by 256
};
} // namespace Usart_enums

template<uintptr_t Base>
struct Usart_
{
    /// USART control register 1
    struct CR1 : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// USART enable
        struct UE : hwreg::Field<CR1, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UE::val(true);
            static constexpr auto Clr = UE::val(false);
        };

        /// USART enable in low-power mode
        struct UESM : hwreg::Field<CR1, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UESM::val(true);
            static constexpr auto Clr = UESM::val(false);
        };

        /// Receiver enable
        struct RE : hwreg::Field<CR1, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RE::val(true);
            static constexpr auto Clr = RE::val(false);
        };

        /// Transmitter enable
        struct TE : hwreg::Field<CR1, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TE::val(true);
            static constexpr auto Clr = TE::val(false);
        };

        /// IDLE interrupt enable
        struct IDLEIE : hwreg::Field<CR1, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IDLEIE::val(true);
            static constexpr auto Clr = IDLEIE::val(false);
        };

        /// RXFIFO not empty interrupt enable
        struct RXFNEIE : hwreg::Field<CR1, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXFNEIE::val(true);
            static constexpr auto Clr = RXFNEIE::val(false);
        };

        /// Transmission complete interrupt enable
        struct TCIE : hwreg::Field<CR1, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCIE::val(true);
            static constexpr auto Clr = TCIE::val(false);
        };

        /// TXFIFO not full interrupt enable
        struct TXFNFIE : hwreg::Field<CR1, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXFNFIE::val(true);
            static constexpr auto Clr = TXFNFIE::val(false);
        };

        /// PE interrupt enable
        struct PEIE : hwreg::Field<CR1, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PEIE::val(true);
            static constexpr auto Clr = PEIE::val(false);
        };

        /// Parity selection
        struct PS : hwreg::Field<CR1, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PS::val(true);
            static constexpr auto Clr = PS::val(false);
        };

        /// Parity control enable
        struct PCE : hwreg::Field<CR1, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PCE::val(true);
            static constexpr auto Clr = PCE::val(false);
        };

        /// Receiver wake-up method
        struct WAKE : hwreg::Field<CR1, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WAKE::val(true);
            static constexpr auto Clr = WAKE::val(false);
        };

        /// Word length bit 0. M1:M0 = 00: 8 data bits, 01: 9 data bits, 10: 7 data bits (parity bit included)
        struct M0 : hwreg::Field<CR1, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = M0::val(true);
            static constexpr auto Clr = M0::val(false);
        };

        /// Mute mode enable
        struct MME : hwreg::Field<CR1, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MME::val(true);
            static constexpr auto Clr = MME::val(false);
        };

        /// Character match interrupt enable
        struct CMIE : hwreg::Field<CR1, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CMIE::val(true);
            static constexpr auto Clr = CMIE::val(false);
        };

        /// Oversampling mode
        struct OVER8 : hwreg::Field<CR1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OVER8::val(true);
            static constexpr auto Clr = OVER8::val(false);
        };

        /// Driver enable deassertion time in sample time units (1/16 bit, 1/8 bit with OVER8 = 1)
        struct DEDT : hwreg::Field<CR1, 0x001f0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Driver enable assertion time in sample time units (1/16 bit, 1/8 bit with OVER8 = 1)
        struct DEAT : hwreg::Field<CR1, 0x03e00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Receiver timeout interrupt enable
        struct RTOIE : hwreg::Field<CR1, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RTOIE::val(true);
            static constexpr auto Clr = RTOIE::val(false);
        };

        /// End of block interrupt enable
        struct EOBIE : hwreg::Field<CR1, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EOBIE::val(true);
            static constexpr auto Clr = EOBIE::val(false);
        };

        /// Word length bit 1, see M0
        struct M1 : hwreg::Field<CR1, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = M1::val(true);
            static constexpr auto Clr = M1::val(false);
        };

        /// FIFO mode enable
        struct FIFOEN : hwreg::Field<CR1, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FIFOEN::val(true);
            static constexpr auto Clr = FIFOEN::val(false);
        };

        /// TXFIFO empty interrupt enable
        struct TXFEIE : hwreg::Field<CR1, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXFEIE::val(true);
            static constexpr auto Clr = TXFEIE::val(false);
        };

        /// RXFIFO Full interrupt enable
        struct RXFFIE : hwreg::Field<CR1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXFFIE::val(true);
            static constexpr auto Clr = RXFFIE::val(false);
        };
    };

    /// USART control register 2
    struct CR2 : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Synchronous slave mode enable
        struct SLVEN : hwreg::Field<CR2, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SLVEN::val(true);
            static constexpr auto Clr = SLVEN::val(false);
        };

        /// When the DIS_NSS bit is set, the NSS pin input is ignored.
        struct DIS_NSS : hwreg::Field<CR2, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DIS_NSS::val(true);
            static constexpr auto Clr = DIS_NSS::val(false);
        };

        /// 7-bit Address Detection/4-bit Address Detection
        struct ADDM7 : hwreg::Field<CR2, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ADDM7::val(true);
            static constexpr auto Clr = ADDM7::val(false);
        };

        /// LIN break detection length
        struct LBDL : hwreg::Field<CR2, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LBDL::val(true);
            static constexpr auto Clr = LBDL::val(false);
        };

        /// LIN break detection interrupt enable
        struct LBDIE : hwreg::Field<CR2, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LBDIE::val(true);
            static constexpr auto Clr = LBDIE::val(false);
        };

        /// Last bit clock pulse
        struct LBCL : hwreg::Field<CR2, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LBCL::val(true);
            static constexpr auto Clr = LBCL::val(false);
        };

        /// Clock phase
        struct CPHA : hwreg::Field<CR2, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CPHA::val(true);
            static constexpr auto Clr = CPHA::val(false);
        };

        /// Clock polarity
        struct CPOL : hwreg::Field<CR2, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CPOL::val(true);
            static constexpr auto Clr = CPOL::val(false);
        };

        /// Clock enable
        struct CLKEN : hwreg::Field<CR2, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CLKEN::val(true);
            static constexpr auto Clr = CLKEN::val(false);
        };

        /// stop bits
        struct STOP : hwreg::Field<CR2, 0x00003000u, Usart_enums::CR2_STOP_E, hwreg::Access::ReadWrite>
        {
            using E = Usart_enums::CR2_STOP_E;
            static constexpr auto One = STOP::val(E::One);
            static constexpr auto Half = STOP::val(E::Half);
            static constexpr auto Two = STOP::val(E::Two);
            static constexpr auto OneAndHalf = STOP::val(E::OneAndHalf);
        };

        /// LIN mode enable
        struct LINEN : hwreg::Field<CR2, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LINEN::val(true);
            static constexpr auto Clr = LINEN::val(false);
        };

        /// Swap TX/RX pins
        struct SWAP : hwreg::Field<CR2, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SWAP::val(true);
            static constexpr auto Clr = SWAP::val(false);
        };

        /// RX pin active level inversion
        struct RXINV : hwreg::Field<CR2, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXINV::val(true);
            static constexpr auto Clr = RXINV::val(false);
        };

        /// TX pin active level inversion
        struct TXINV : hwreg::Field<CR2, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXINV::val(true);
            static constexpr auto Clr = TXINV::val(false);
        };

        /// Binary data inversion
        struct DATAINV : hwreg::Field<CR2, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DATAINV::val(true);
            static constexpr auto Clr = DATAINV::val(false);
        };

        /// Most significant bit first
        struct MSBFIRST : hwreg::Field<CR2, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MSBFIRST::val(true);
            static constexpr auto Clr = MSBFIRST::val(false);
        };

        /// Auto baud rate enable
        struct ABREN : hwreg::Field<CR2, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ABREN::val(true);
            static constexpr auto Clr = ABREN::val(false);
        };

        /// Auto baud rate mode
        ///   0x0: Measurement of the start bit is used to detect the baud rate.
        ///   0x1: Falling edge to falling edge measurement (the received frame must start with a single bit = 1 -> Frame = Start10xxxxxx)
        ///   0x2: 0x7F frame detection.
        ///   0x3: 0x55 frame detection
        struct ABRMOD : hwreg::Field<CR2, 0x00600000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Receiver timeout enable
        struct RTOEN : hwreg::Field<CR2, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RTOEN::val(true);
            static constexpr auto Clr = RTOEN::val(false);
        };

        /// Address of the USART node
        struct ADD : hwreg::Field<CR2, 0xff000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// USART control register 3
    struct CR3 : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Error interrupt enable
        struct EIE : hwreg::Field<CR3, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EIE::val(true);
            static constexpr auto Clr = EIE::val(false);
        };

        /// IrDA mode enable
        struct IREN : hwreg::Field<CR3, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IREN::val(true);
            static constexpr auto Clr = IREN::val(false);
        };

        /// IrDA low-power
        struct IRLP : hwreg::Field<CR3, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IRLP::val(true);
            static constexpr auto Clr = IRLP::val(false);
        };

        /// Half-duplex selection
        struct HDSEL : hwreg::Field<CR3, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HDSEL::val(true);
            static constexpr auto Clr = HDSEL::val(false);
        };

        /// Smartcard NACK enable
        struct NACK : hwreg::Field<CR3, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NACK::val(true);
            static constexpr auto Clr = NACK::val(false);
        };

        /// Smartcard mode enable
        struct SCEN : hwreg::Field<CR3, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SCEN::val(true);
            static constexpr auto Clr = SCEN::val(false);
        };

        /// DMA enable receiver
        struct DMAR : hwreg::Field<CR3, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DMAR::val(true);
            static constexpr auto Clr = DMAR::val(false);
        };

        /// DMA enable transmitter
        struct DMAT : hwreg::Field<CR3, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DMAT::val(true);
            static constexpr auto Clr = DMAT::val(false);
        };

        /// RTS enable
        struct RTSE : hwreg::Field<CR3, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RTSE::val(true);
            static constexpr auto Clr = RTSE::val(false);
        };

        /// CTS enable
        struct CTSE : hwreg::Field<CR3, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CTSE::val(true);
            static constexpr auto Clr = CTSE::val(false);
        };

        /// CTS interrupt enable
        struct CTSIE : hwreg::Field<CR3, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CTSIE::val(true);
            static constexpr auto Clr = CTSIE::val(false);
        };

        /// One sample bit method enable
        struct ONEBIT : hwreg::Field<CR3, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ONEBIT::val(true);
            static constexpr auto Clr = ONEBIT::val(false);
        };

        /// Overrun Disable
        struct OVRDIS : hwreg::Field<CR3, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OVRDIS::val(true);
            static constexpr auto Clr = OVRDIS::val(false);
        };

        /// DMA Disable on reception Error
        struct DDRE : hwreg::Field<CR3, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DDRE::val(true);
            static constexpr auto Clr = DDRE::val(false);
        };

        /// Driver enable mode
        struct DEM : hwreg::Field<CR3, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DEM::val(true);
            static constexpr auto Clr = DEM::val(false);
        };

        /// Driver enable polarity selection
        struct DEP : hwreg::Field<CR3, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DEP::val(true);
            static constexpr auto Clr = DEP::val(false);
        };

        /// Smartcard auto-retry count
        ///   0x0: retransmission disabled - No automatic retransmission in transmission mode.
        struct SCARCNT : hwreg::Field<CR3, 0x000e0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Wake-up from low-power mode interrupt flag selection
        struct WUS0 : hwreg::Field<CR3, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUS0::val(true);
            static constexpr auto Clr = WUS0::val(false);
        };

        /// Wake-up from low-power mode interrupt flag selection
        struct WUS1 : hwreg::Field<CR3, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUS1::val(true);
            static constexpr auto Clr = WUS1::val(false);
        };

        /// Wake-up from low-power mode interrupt enable
        struct WUFIE : hwreg::Field<CR3, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUFIE::val(true);
            static constexpr auto Clr = WUFIE::val(false);
        };

        /// TXFIFO threshold interrupt enable
        struct TXFTIE : hwreg::Field<CR3, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXFTIE::val(true);
            static constexpr auto Clr = TXFTIE::val(false);
        };

        /// Transmission Complete before guard time, interrupt enable
        struct TCBGTIE : hwreg::Field<CR3, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCBGTIE::val(true);
            static constexpr auto Clr = TCBGTIE::val(false);
        };

        /// Receive FIFO threshold configuration
        struct RXFTCFG : hwreg::Field<CR3, 0x0e000000u, Usart_enums::CR3_RXFTCFG_E, hwreg::Access::ReadWrite>
        {
            using E = Usart_enums::CR3_RXFTCFG_E;
            static constexpr auto Eighth = RXFTCFG::val(E::Eighth);
            static constexpr auto Quarter = RXFTCFG::val(E::Quarter);
            static constexpr auto Half = RXFTCFG::val(E::Half);
            static constexpr auto ThreeQuarters = RXFTCFG::val(E::ThreeQuarters);
            static constexpr auto SevenEighths = RXFTCFG::val(E::SevenEighths);
            static constexpr auto Full = RXFTCFG::val(E::Full);
        };

        /// RXFIFO threshold interrupt enable
        struct RXFTIE : hwreg::Field<CR3, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXFTIE::val(true);
            static constexpr auto Clr = RXFTIE::val(false);
        };

        /// TXFIFO threshold configuration
        struct TXFTCFG : hwreg::Field<CR3, 0xe0000000u, Usart_enums::CR3_TXFTCFG_E, hwreg::Access::ReadWrite>
        {
            using E = Usart_enums::CR3_TXFTCFG_E;
            static constexpr auto Eighth = TXFTCFG::val(E::Eighth);
            static constexpr auto Quarter = TXFTCFG::val(E::Quarter);
            static constexpr auto Half = TXFTCFG::val(E::Half);
            static constexpr auto ThreeQuarters = TXFTCFG::val(E::ThreeQuarters);
            static constexpr auto SevenEighths = TXFTCFG::val(E::SevenEighths);
            static constexpr auto Empty = TXFTCFG::val(E::Empty);
        };
    };

    /// USART baud rate register
    struct BRR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Baud rate divider: usart_ker_ck_pres / baud rate with OVER8 = 0 (16..65535). With OVER8 = 1 see RM0481 (BRR[3] = 0, BRR[2:0] = USARTDIV[3:0] >> 1)
        struct VALUE : hwreg::Field<BRR, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<16, 65535>> {};
    };

    /// USART guard time and prescaler register
    struct GTPR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Prescaler value
        ///   0x1: divides the source clock by 1
        ///   0x2: divides the source clock by 2
        ///   0x3: divides the source clock by 6
        struct PSC : hwreg::Field<GTPR, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Guard time value
        struct GT : hwreg::Field<GTPR, 0x0000ff00u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// USART receiver timeout register
    struct RTOR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Receiver timeout value
        struct RTO : hwreg::Field<RTOR, 0x00ffffffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Block Length
        struct BLEN : hwreg::Field<RTOR, 0xff000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// USART request register
    struct RQR : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Auto baud rate request
        struct ABRRQ : hwreg::Field<RQR, 0x00000001u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = ABRRQ::val(true);
            static constexpr auto Clr = ABRRQ::val(false);
        };

        /// Send break request
        struct SBKRQ : hwreg::Field<RQR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = SBKRQ::val(true);
            static constexpr auto Clr = SBKRQ::val(false);
        };

        /// Mute mode request
        struct MMRQ : hwreg::Field<RQR, 0x00000004u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = MMRQ::val(true);
            static constexpr auto Clr = MMRQ::val(false);
        };

        /// Receive data flush request
        struct RXFRQ : hwreg::Field<RQR, 0x00000008u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = RXFRQ::val(true);
            static constexpr auto Clr = RXFRQ::val(false);
        };

        /// Transmit data flush request
        struct TXFRQ : hwreg::Field<RQR, 0x00000010u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TXFRQ::val(true);
            static constexpr auto Clr = TXFRQ::val(false);
        };
    };

    /// USART interrupt and status register
    struct ISR : hwreg::Reg<Base + 0x01cu, 0x000000c0u, hwreg::Access::ReadOnly>
    {
        /// Parity error
        struct PE : hwreg::Field<ISR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PE::is(true);
            static constexpr auto Clr = PE::is(false);
        };

        /// Framing error
        struct FE : hwreg::Field<ISR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = FE::is(true);
            static constexpr auto Clr = FE::is(false);
        };

        /// Noise detection flag
        struct NE : hwreg::Field<ISR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = NE::is(true);
            static constexpr auto Clr = NE::is(false);
        };

        /// Overrun error
        struct ORE : hwreg::Field<ISR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ORE::is(true);
            static constexpr auto Clr = ORE::is(false);
        };

        /// Idle line detected
        struct IDLE : hwreg::Field<ISR, 0x00000010u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IDLE::is(true);
            static constexpr auto Clr = IDLE::is(false);
        };

        /// RXFIFO not empty
        struct RXFNE : hwreg::Field<ISR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RXFNE::is(true);
            static constexpr auto Clr = RXFNE::is(false);
        };

        /// Transmission complete
        struct TC : hwreg::Field<ISR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TC::is(true);
            static constexpr auto Clr = TC::is(false);
        };

        /// TXFIFO not full
        struct TXFNF : hwreg::Field<ISR, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TXFNF::is(true);
            static constexpr auto Clr = TXFNF::is(false);
        };

        /// LIN break detection flag
        struct LBDF : hwreg::Field<ISR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = LBDF::is(true);
            static constexpr auto Clr = LBDF::is(false);
        };

        /// CTS interrupt flag
        struct CTSIF : hwreg::Field<ISR, 0x00000200u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CTSIF::is(true);
            static constexpr auto Clr = CTSIF::is(false);
        };

        /// CTS flag
        struct CTS : hwreg::Field<ISR, 0x00000400u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CTS::is(true);
            static constexpr auto Clr = CTS::is(false);
        };

        /// Receiver timeout
        struct RTOF : hwreg::Field<ISR, 0x00000800u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RTOF::is(true);
            static constexpr auto Clr = RTOF::is(false);
        };

        /// End of block flag
        struct EOBF : hwreg::Field<ISR, 0x00001000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EOBF::is(true);
            static constexpr auto Clr = EOBF::is(false);
        };

        /// SPI slave underrun error flag
        struct UDR : hwreg::Field<ISR, 0x00002000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = UDR::is(true);
            static constexpr auto Clr = UDR::is(false);
        };

        /// Auto baud rate error
        struct ABRE : hwreg::Field<ISR, 0x00004000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ABRE::is(true);
            static constexpr auto Clr = ABRE::is(false);
        };

        /// Auto baud rate flag
        struct ABRF : hwreg::Field<ISR, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ABRF::is(true);
            static constexpr auto Clr = ABRF::is(false);
        };

        /// Busy flag
        struct BUSY : hwreg::Field<ISR, 0x00010000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BUSY::is(true);
            static constexpr auto Clr = BUSY::is(false);
        };

        /// Character match flag
        struct CMF : hwreg::Field<ISR, 0x00020000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CMF::is(true);
            static constexpr auto Clr = CMF::is(false);
        };

        /// Send break flag
        struct SBKF : hwreg::Field<ISR, 0x00040000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SBKF::is(true);
            static constexpr auto Clr = SBKF::is(false);
        };

        /// Receiver wake-up from mute mode
        struct RWU : hwreg::Field<ISR, 0x00080000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RWU::is(true);
            static constexpr auto Clr = RWU::is(false);
        };

        /// Wake-up from low-power mode flag
        struct WUF : hwreg::Field<ISR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF::is(true);
            static constexpr auto Clr = WUF::is(false);
        };

        /// Transmit enable acknowledge flag
        struct TEACK : hwreg::Field<ISR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TEACK::is(true);
            static constexpr auto Clr = TEACK::is(false);
        };

        /// Receive enable acknowledge flag
        struct REACK : hwreg::Field<ISR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = REACK::is(true);
            static constexpr auto Clr = REACK::is(false);
        };

        /// TXFIFO Empty
        struct TXFE : hwreg::Field<ISR, 0x00800000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TXFE::is(true);
            static constexpr auto Clr = TXFE::is(false);
        };

        /// RXFIFO Full
        struct RXFF : hwreg::Field<ISR, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RXFF::is(true);
            static constexpr auto Clr = RXFF::is(false);
        };

        /// Transmission complete before guard time flag
        struct TCBGT : hwreg::Field<ISR, 0x02000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TCBGT::is(true);
            static constexpr auto Clr = TCBGT::is(false);
        };

        /// RXFIFO threshold flag
        struct RXFT : hwreg::Field<ISR, 0x04000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RXFT::is(true);
            static constexpr auto Clr = RXFT::is(false);
        };

        /// TXFIFO threshold flag
        struct TXFT : hwreg::Field<ISR, 0x08000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TXFT::is(true);
            static constexpr auto Clr = TXFT::is(false);
        };
    };

    /// USART interrupt flag clear register
    struct ICR : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Parity error clear flag
        struct PECF : hwreg::Field<ICR, 0x00000001u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = PECF::val(true);
            static constexpr auto Clr = PECF::val(false);
        };

        /// Framing error clear flag
        struct FECF : hwreg::Field<ICR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = FECF::val(true);
            static constexpr auto Clr = FECF::val(false);
        };

        /// Noise detected clear flag
        struct NECF : hwreg::Field<ICR, 0x00000004u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = NECF::val(true);
            static constexpr auto Clr = NECF::val(false);
        };

        /// Overrun error clear flag
        struct ORECF : hwreg::Field<ICR, 0x00000008u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = ORECF::val(true);
            static constexpr auto Clr = ORECF::val(false);
        };

        /// Idle line detected clear flag
        struct IDLECF : hwreg::Field<ICR, 0x00000010u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = IDLECF::val(true);
            static constexpr auto Clr = IDLECF::val(false);
        };

        /// TXFIFO empty clear flag
        struct TXFECF : hwreg::Field<ICR, 0x00000020u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TXFECF::val(true);
            static constexpr auto Clr = TXFECF::val(false);
        };

        /// Transmission complete clear flag
        struct TCCF : hwreg::Field<ICR, 0x00000040u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TCCF::val(true);
            static constexpr auto Clr = TCCF::val(false);
        };

        /// Transmission complete before Guard time clear flag
        struct TCBGTCF : hwreg::Field<ICR, 0x00000080u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TCBGTCF::val(true);
            static constexpr auto Clr = TCBGTCF::val(false);
        };

        /// LIN break detection clear flag
        struct LBDCF : hwreg::Field<ICR, 0x00000100u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = LBDCF::val(true);
            static constexpr auto Clr = LBDCF::val(false);
        };

        /// CTS clear flag
        struct CTSCF : hwreg::Field<ICR, 0x00000200u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CTSCF::val(true);
            static constexpr auto Clr = CTSCF::val(false);
        };

        /// Receiver timeout clear flag
        struct RTOCF : hwreg::Field<ICR, 0x00000800u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = RTOCF::val(true);
            static constexpr auto Clr = RTOCF::val(false);
        };

        /// End of block clear flag
        struct EOBCF : hwreg::Field<ICR, 0x00001000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = EOBCF::val(true);
            static constexpr auto Clr = EOBCF::val(false);
        };

        /// SPI slave underrun clear flag
        struct UDRCF : hwreg::Field<ICR, 0x00002000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = UDRCF::val(true);
            static constexpr auto Clr = UDRCF::val(false);
        };

        /// Character match clear flag
        struct CMCF : hwreg::Field<ICR, 0x00020000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CMCF::val(true);
            static constexpr auto Clr = CMCF::val(false);
        };

        /// Wake-up from low-power mode clear flag
        struct WUCF : hwreg::Field<ICR, 0x00100000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = WUCF::val(true);
            static constexpr auto Clr = WUCF::val(false);
        };
    };

    /// USART receive data register
    struct RDR : hwreg::Reg<Base + 0x024u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Receive data value
        struct VALUE : hwreg::Field<RDR, 0x000001ffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// USART transmit data register
    struct TDR : hwreg::Reg<Base + 0x028u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Transmit data value
        struct VALUE : hwreg::Field<TDR, 0x000001ffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// USART prescaler register
    struct PRESC : hwreg::Reg<Base + 0x02cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Clock prescaler
        struct PRESCALER : hwreg::Field<PRESC, 0x0000000fu, Usart_enums::PRESC_PRESCALER_E, hwreg::Access::ReadWrite>
        {
            using E = Usart_enums::PRESC_PRESCALER_E;
            static constexpr auto Div1 = PRESCALER::val(E::Div1);
            static constexpr auto Div2 = PRESCALER::val(E::Div2);
            static constexpr auto Div4 = PRESCALER::val(E::Div4);
            static constexpr auto Div6 = PRESCALER::val(E::Div6);
            static constexpr auto Div8 = PRESCALER::val(E::Div8);
            static constexpr auto Div10 = PRESCALER::val(E::Div10);
            static constexpr auto Div12 = PRESCALER::val(E::Div12);
            static constexpr auto Div16 = PRESCALER::val(E::Div16);
            static constexpr auto Div32 = PRESCALER::val(E::Div32);
            static constexpr auto Div64 = PRESCALER::val(E::Div64);
            static constexpr auto Div128 = PRESCALER::val(E::Div128);
            static constexpr auto Div256 = PRESCALER::val(E::Div256);
        };
    };
};
} // namespace detail

/// USART: USART address block description
using usart1 = detail::Usart_<hwreg::secure ? 0x50013800u : 0x40013800u>;
/// USART2: USART address block description
using usart2 = detail::Usart_<hwreg::secure ? 0x50004400u : 0x40004400u>;
/// USART3: USART address block description
using usart3 = detail::Usart_<hwreg::secure ? 0x50004800u : 0x40004800u>;
/// UART4: USART address block description
using uart4 = detail::Usart_<hwreg::secure ? 0x50004c00u : 0x40004c00u>;
/// UART5: USART address block description
using uart5 = detail::Usart_<hwreg::secure ? 0x50005000u : 0x40005000u>;
/// USART6: USART address block description
using usart6 = detail::Usart_<hwreg::secure ? 0x50006400u : 0x40006400u>;

} // namespace hw

#endif /* HWREG_HW_USART_HPP_ */
