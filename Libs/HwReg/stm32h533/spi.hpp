// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: SPI, SPI2, SPI3, SPI4 - SPI address block description

#ifndef HWREG_HW_SPI_HPP_
#define HWREG_HW_SPI_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Spi_enums
{
/// CFG1.MBR: master baud rate prescaler setting
enum class CFG1_MBR_E : uint32_t
{
    Div2 = 0,  ///< SPI master clock/2
    Div4 = 1,  ///< SPI master clock/4
    Div8 = 2,  ///< SPI master clock/8
    Div16 = 3,  ///< SPI master clock/16
    Div32 = 4,  ///< SPI master clock/32
    Div64 = 5,  ///< SPI master clock/64
    Div128 = 6,  ///< SPI master clock/128
    Div256 = 7,  ///< SPI master clock/256
};

/// CFG2.COMM: SPI Communication Mode
enum class CFG2_COMM_E : uint32_t
{
    FullDuplex = 0,  ///< full-duplex
    Transmitter = 1,  ///< simplex transmitter
    Receiver = 2,  ///< simplex receiver
    HalfDuplex = 3,  ///< half-duplex
};

/// CFG2.SP: serial protocol
enum class CFG2_SP_E : uint32_t
{
    Motorola = 0,  ///< SPI Motorola
    TI = 1,  ///< SPI TI
};
} // namespace Spi_enums

template<uintptr_t Base>
struct Spi_
{
    /// SPI/I2S control register 1
    struct CR1 : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// serial peripheral enable
        struct SPE : hwreg::Field<CR1, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPE::val(true);
            static constexpr auto Clr = SPE::val(false);
        };

        /// master automatic suspension in Receive mode
        struct MASRX : hwreg::Field<CR1, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MASRX::val(true);
            static constexpr auto Clr = MASRX::val(false);
        };

        /// master transfer start
        struct CSTART : hwreg::Field<CR1, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSTART::val(true);
            static constexpr auto Clr = CSTART::val(false);
        };

        /// master suspend request
        struct CSUSP : hwreg::Field<CR1, 0x00000400u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CSUSP::val(true);
            static constexpr auto Clr = CSUSP::val(false);
        };

        /// Rx/Tx direction at half-duplex mode
        struct HDDIR : hwreg::Field<CR1, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HDDIR::val(true);
            static constexpr auto Clr = HDDIR::val(false);
        };

        /// internal SS signal input level
        struct SSI : hwreg::Field<CR1, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSI::val(true);
            static constexpr auto Clr = SSI::val(false);
        };

        /// 32-bit CRC polynomial configuration
        struct CRC33_17 : hwreg::Field<CR1, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRC33_17::val(true);
            static constexpr auto Clr = CRC33_17::val(false);
        };

        /// CRC calculation initialization pattern control for receiver
        struct RCRCINI : hwreg::Field<CR1, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RCRCINI::val(true);
            static constexpr auto Clr = RCRCINI::val(false);
        };

        /// CRC calculation initialization pattern control for transmitter
        struct TCRCINI : hwreg::Field<CR1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCRCINI::val(true);
            static constexpr auto Clr = TCRCINI::val(false);
        };

        /// locking the AF configuration of associated I/Os
        struct IOLOCK : hwreg::Field<CR1, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IOLOCK::val(true);
            static constexpr auto Clr = IOLOCK::val(false);
        };
    };

    /// SPI/I2S control register 2
    struct CR2 : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Number of frames of the transfer (0 = endless). Only writable with SPE = 0
        struct TSIZE : hwreg::Field<CR2, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// SPI/I2S configuration register 1
    struct CFG1 : hwreg::Reg<Base + 0x008u, 0x00070007u, hwreg::Access::ReadWrite>
    {
        /// Frame size in bits (4..32, limited feature set instances 4..16)
        struct DSIZE : hwreg::Field<CFG1, 0x0000001fu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<4, 32>, -1> {};

        /// FIFO threshold in frames (1..16, limited feature set instances 1..8)
        struct FTHLV : hwreg::Field<CFG1, 0x000001e0u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 16>, -1> {};

        /// behavior of slave transmitter at underrun condition
        struct UDRCFG : hwreg::Field<CFG1, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UDRCFG::val(true);
            static constexpr auto Clr = UDRCFG::val(false);
        };

        /// Rx DMA stream enable
        struct RXDMAEN : hwreg::Field<CFG1, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXDMAEN::val(true);
            static constexpr auto Clr = RXDMAEN::val(false);
        };

        /// Tx DMA stream enable
        struct TXDMAEN : hwreg::Field<CFG1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXDMAEN::val(true);
            static constexpr auto Clr = TXDMAEN::val(false);
        };

        /// CRC length in bits (4..32)
        struct CRCSIZE : hwreg::Field<CFG1, 0x001f0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<4, 32>, -1> {};

        /// hardware CRC computation enable
        struct CRCEN : hwreg::Field<CFG1, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRCEN::val(true);
            static constexpr auto Clr = CRCEN::val(false);
        };

        /// master baud rate prescaler setting
        struct MBR : hwreg::Field<CFG1, 0x70000000u, Spi_enums::CFG1_MBR_E, hwreg::Access::ReadWrite>
        {
            using E = Spi_enums::CFG1_MBR_E;
            static constexpr auto Div2 = MBR::val(E::Div2);
            static constexpr auto Div4 = MBR::val(E::Div4);
            static constexpr auto Div8 = MBR::val(E::Div8);
            static constexpr auto Div16 = MBR::val(E::Div16);
            static constexpr auto Div32 = MBR::val(E::Div32);
            static constexpr auto Div64 = MBR::val(E::Div64);
            static constexpr auto Div128 = MBR::val(E::Div128);
            static constexpr auto Div256 = MBR::val(E::Div256);
        };

        /// bypass of the prescaler at master baud rate clock generator
        struct BPASS : hwreg::Field<CFG1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BPASS::val(true);
            static constexpr auto Clr = BPASS::val(false);
        };
    };

    /// SPI/I2S configuration register 2
    struct CFG2 : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Master SS Idleness
        ///   0x0: no extra delay
        ///   0x1: 1 clock cycle period delay added
        ///   0xf: 15 clock cycle periods delay added
        struct MSSI : hwreg::Field<CFG2, 0x0000000fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// master Inter-Data Idleness
        ///   0x0: no delay
        ///   0x1: 1 clock cycle period delay
        ///   0xf: 15 clock cycle periods delay
        struct MIDI : hwreg::Field<CFG2, 0x000000f0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// RDY signal input/output management
        struct RDIOM : hwreg::Field<CFG2, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RDIOM::val(true);
            static constexpr auto Clr = RDIOM::val(false);
        };

        /// RDY signal input/output polarity
        struct RDIOP : hwreg::Field<CFG2, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RDIOP::val(true);
            static constexpr auto Clr = RDIOP::val(false);
        };

        /// swap functionality of MISO and MOSI pins
        struct IOSWP : hwreg::Field<CFG2, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IOSWP::val(true);
            static constexpr auto Clr = IOSWP::val(false);
        };

        /// SPI Communication Mode
        struct COMM : hwreg::Field<CFG2, 0x00060000u, Spi_enums::CFG2_COMM_E, hwreg::Access::ReadWrite>
        {
            using E = Spi_enums::CFG2_COMM_E;
            static constexpr auto FullDuplex = COMM::val(E::FullDuplex);
            static constexpr auto Transmitter = COMM::val(E::Transmitter);
            static constexpr auto Receiver = COMM::val(E::Receiver);
            static constexpr auto HalfDuplex = COMM::val(E::HalfDuplex);
        };

        /// serial protocol
        struct SP : hwreg::Field<CFG2, 0x00380000u, Spi_enums::CFG2_SP_E, hwreg::Access::ReadWrite>
        {
            using E = Spi_enums::CFG2_SP_E;
            static constexpr auto Motorola = SP::val(E::Motorola);
            static constexpr auto TI = SP::val(E::TI);
        };

        /// SPI master
        struct MASTER : hwreg::Field<CFG2, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MASTER::val(true);
            static constexpr auto Clr = MASTER::val(false);
        };

        /// data frame format
        struct LSBFRST : hwreg::Field<CFG2, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSBFRST::val(true);
            static constexpr auto Clr = LSBFRST::val(false);
        };

        /// clock phase
        struct CPHA : hwreg::Field<CFG2, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CPHA::val(true);
            static constexpr auto Clr = CPHA::val(false);
        };

        /// clock polarity
        struct CPOL : hwreg::Field<CFG2, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CPOL::val(true);
            static constexpr auto Clr = CPOL::val(false);
        };

        /// software management of SS signal input
        struct SSM : hwreg::Field<CFG2, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSM::val(true);
            static constexpr auto Clr = SSM::val(false);
        };

        /// SS input/output polarity
        struct SSIOP : hwreg::Field<CFG2, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSIOP::val(true);
            static constexpr auto Clr = SSIOP::val(false);
        };

        /// SS output enable
        struct SSOE : hwreg::Field<CFG2, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSOE::val(true);
            static constexpr auto Clr = SSOE::val(false);
        };

        /// SS output management in master mode
        struct SSOM : hwreg::Field<CFG2, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSOM::val(true);
            static constexpr auto Clr = SSOM::val(false);
        };

        /// alternate function GPIOs control
        struct AFCNTR : hwreg::Field<CFG2, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AFCNTR::val(true);
            static constexpr auto Clr = AFCNTR::val(false);
        };
    };

    /// SPI/I2S interrupt enable register
    struct IER : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// RXP interrupt enable
        struct RXPIE : hwreg::Field<IER, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RXPIE::val(true);
            static constexpr auto Clr = RXPIE::val(false);
        };

        /// TXP interrupt enable
        struct TXPIE : hwreg::Field<IER, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXPIE::val(true);
            static constexpr auto Clr = TXPIE::val(false);
        };

        /// DXP interrupt enabled
        struct DXPIE : hwreg::Field<IER, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DXPIE::val(true);
            static constexpr auto Clr = DXPIE::val(false);
        };

        /// EOT, SUSP and TXC interrupt enable
        struct EOTIE : hwreg::Field<IER, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EOTIE::val(true);
            static constexpr auto Clr = EOTIE::val(false);
        };

        /// TXTFIE interrupt enable
        struct TXTFIE : hwreg::Field<IER, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TXTFIE::val(true);
            static constexpr auto Clr = TXTFIE::val(false);
        };

        /// UDR interrupt enable
        struct UDRIE : hwreg::Field<IER, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UDRIE::val(true);
            static constexpr auto Clr = UDRIE::val(false);
        };

        /// OVR interrupt enable
        struct OVRIE : hwreg::Field<IER, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OVRIE::val(true);
            static constexpr auto Clr = OVRIE::val(false);
        };

        /// CRC error interrupt enable
        struct CRCEIE : hwreg::Field<IER, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRCEIE::val(true);
            static constexpr auto Clr = CRCEIE::val(false);
        };

        /// TIFRE interrupt enable
        struct TIFREIE : hwreg::Field<IER, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIFREIE::val(true);
            static constexpr auto Clr = TIFREIE::val(false);
        };

        /// mode Fault interrupt enable
        struct MODFIE : hwreg::Field<IER, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MODFIE::val(true);
            static constexpr auto Clr = MODFIE::val(false);
        };
    };

    /// SPI/I2S status register
    struct SR : hwreg::Reg<Base + 0x014u, 0x00001002u, hwreg::Access::ReadOnly>
    {
        /// Rx-packet available
        struct RXP : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RXP::is(true);
            static constexpr auto Clr = RXP::is(false);
        };

        /// Tx-packet space available
        struct TXP : hwreg::Field<SR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TXP::is(true);
            static constexpr auto Clr = TXP::is(false);
        };

        /// duplex packet
        struct DXP : hwreg::Field<SR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DXP::is(true);
            static constexpr auto Clr = DXP::is(false);
        };

        /// end of transfer
        struct EOT : hwreg::Field<SR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EOT::is(true);
            static constexpr auto Clr = EOT::is(false);
        };

        /// transmission transfer filled
        struct TXTF : hwreg::Field<SR, 0x00000010u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TXTF::is(true);
            static constexpr auto Clr = TXTF::is(false);
        };

        /// underrun
        struct UDR : hwreg::Field<SR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = UDR::is(true);
            static constexpr auto Clr = UDR::is(false);
        };

        /// overrun
        struct OVR : hwreg::Field<SR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OVR::is(true);
            static constexpr auto Clr = OVR::is(false);
        };

        /// CRC error
        struct CRCE : hwreg::Field<SR, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CRCE::is(true);
            static constexpr auto Clr = CRCE::is(false);
        };

        /// TI frame format error
        struct TIFRE : hwreg::Field<SR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TIFRE::is(true);
            static constexpr auto Clr = TIFRE::is(false);
        };

        /// mode fault
        struct MODF : hwreg::Field<SR, 0x00000200u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = MODF::is(true);
            static constexpr auto Clr = MODF::is(false);
        };

        /// suspension status
        struct SUSP : hwreg::Field<SR, 0x00000800u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SUSP::is(true);
            static constexpr auto Clr = SUSP::is(false);
        };

        /// TxFIFO transmission complete
        struct TXC : hwreg::Field<SR, 0x00001000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TXC::is(true);
            static constexpr auto Clr = TXC::is(false);
        };

        /// RxFIFO packing level
        ///   0x0: no next frame is available at RxFIFO
        ///   0x1: 1 frame is available
        ///   0x2: 2 frames are available*
        ///   0x3: 3 frames are available*
        struct RXPLVL : hwreg::Field<SR, 0x00006000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// RxFIFO word not empty
        struct RXWNE : hwreg::Field<SR, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RXWNE::is(true);
            static constexpr auto Clr = RXWNE::is(false);
        };

        /// number of data frames remaining in current TSIZE session
        struct CTSIZE : hwreg::Field<SR, 0xffff0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// SPI/I2S interrupt/status flags clear register
    struct IFCR : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// end of transfer flag clear
        struct EOTC : hwreg::Field<IFCR, 0x00000008u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = EOTC::val(true);
            static constexpr auto Clr = EOTC::val(false);
        };

        /// transmission transfer filled flag clear
        struct TXTFC : hwreg::Field<IFCR, 0x00000010u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TXTFC::val(true);
            static constexpr auto Clr = TXTFC::val(false);
        };

        /// underrun flag clear
        struct UDRC : hwreg::Field<IFCR, 0x00000020u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = UDRC::val(true);
            static constexpr auto Clr = UDRC::val(false);
        };

        /// overrun flag clear
        struct OVRC : hwreg::Field<IFCR, 0x00000040u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = OVRC::val(true);
            static constexpr auto Clr = OVRC::val(false);
        };

        /// CRC error flag clear
        struct CRCEC : hwreg::Field<IFCR, 0x00000080u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CRCEC::val(true);
            static constexpr auto Clr = CRCEC::val(false);
        };

        /// TI frame format error flag clear
        struct TIFREC : hwreg::Field<IFCR, 0x00000100u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TIFREC::val(true);
            static constexpr auto Clr = TIFREC::val(false);
        };

        /// mode fault flag clear
        struct MODFC : hwreg::Field<IFCR, 0x00000200u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = MODFC::val(true);
            static constexpr auto Clr = MODFC::val(false);
        };

        /// Suspend flag clear
        struct SUSPC : hwreg::Field<IFCR, 0x00000800u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = SUSPC::val(true);
            static constexpr auto Clr = SUSPC::val(false);
        };
    };

    /// /I2SSPI/I2S transmit data register
    struct TXDR : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// transmit data register
        struct VALUE : hwreg::Field<TXDR, 0xffffffffu, uint32_t, hwreg::Access::WriteOnly> {};
    };

    /// SPI/I2S receive data register
    struct RXDR : hwreg::Reg<Base + 0x030u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// receive data register
        struct VALUE : hwreg::Field<RXDR, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// SPI/I2S polynomial register
    struct CRCPOLY : hwreg::Reg<Base + 0x040u, 0x00000107u, hwreg::Access::ReadWrite>
    {
        /// CRC polynomial register
        struct VALUE : hwreg::Field<CRCPOLY, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// SPI/I2S transmitter CRC register
    struct TXCRC : hwreg::Reg<Base + 0x044u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// CRC register for transmitter
        struct VALUE : hwreg::Field<TXCRC, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// SPI/I2S receiver CRC register
    struct RXCRC : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// CRC register for receiver
        struct VALUE : hwreg::Field<RXCRC, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// SPI underrun data register
    struct UDRDR : hwreg::Reg<Base + 0x04cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// data at slave underrun condition
        struct VALUE : hwreg::Field<UDRDR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// SPI/I2S configuration register
    struct I2SCFGR : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// I2S mode selection
        struct I2SMOD : hwreg::Field<I2SCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2SMOD::val(true);
            static constexpr auto Clr = I2SMOD::val(false);
        };

        /// I2S configuration mode
        ///   0x0: slave - transmit
        ///   0x1: slave - receive
        ///   0x2: master - transmit
        ///   0x3: master - receive
        ///   0x4: slave - Full Duplex
        ///   0x5: master - Full Duplex
        struct I2SCFG : hwreg::Field<I2SCFGR, 0x0000000eu, uint32_t, hwreg::Access::ReadWrite> {};

        /// I2S standard selection
        ///   0x0: I2S Philips standard.
        ///   0x1: MSB justified standard (left justified)
        ///   0x2: LSB justified standard (right justified)
        ///   0x3: PCM standard
        struct I2SSTD : hwreg::Field<I2SCFGR, 0x00000030u, uint32_t, hwreg::Access::ReadWrite> {};

        /// PCM frame synchronization
        struct PCMSYNC : hwreg::Field<I2SCFGR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PCMSYNC::val(true);
            static constexpr auto Clr = PCMSYNC::val(false);
        };

        /// data length to be transferred.
        ///   0x0: 16-bit data length
        ///   0x1: 24-bit data length
        ///   0x2: 32-bit data length
        ///   0x3: Not allowed
        struct DATLEN : hwreg::Field<I2SCFGR, 0x00000300u, uint32_t, hwreg::Access::ReadWrite> {};

        /// channel length (number of bits per audio channel)
        struct CHLEN : hwreg::Field<I2SCFGR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CHLEN::val(true);
            static constexpr auto Clr = CHLEN::val(false);
        };

        /// serial audio clock polarity
        struct CKPOL : hwreg::Field<I2SCFGR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CKPOL::val(true);
            static constexpr auto Clr = CKPOL::val(false);
        };

        /// fixed channel length in slave
        struct FIXCH : hwreg::Field<I2SCFGR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FIXCH::val(true);
            static constexpr auto Clr = FIXCH::val(false);
        };

        /// word select inversion
        struct WSINV : hwreg::Field<I2SCFGR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WSINV::val(true);
            static constexpr auto Clr = WSINV::val(false);
        };

        /// data format
        struct DATFMT : hwreg::Field<I2SCFGR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DATFMT::val(true);
            static constexpr auto Clr = DATFMT::val(false);
        };

        /// I2S linear prescaler
        struct I2SDIV : hwreg::Field<I2SCFGR, 0x00ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// odd factor for the prescaler
        struct ODD : hwreg::Field<I2SCFGR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ODD::val(true);
            static constexpr auto Clr = ODD::val(false);
        };

        /// master clock output enable
        struct MCKOE : hwreg::Field<I2SCFGR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MCKOE::val(true);
            static constexpr auto Clr = MCKOE::val(false);
        };
    };
};
} // namespace detail

/// SPI: SPI address block description
using spi1 = detail::Spi_<hwreg::secure ? 0x50013000u : 0x40013000u>;
/// SPI2: SPI address block description
using spi2 = detail::Spi_<hwreg::secure ? 0x50003800u : 0x40003800u>;
/// SPI3: SPI address block description
using spi3 = detail::Spi_<hwreg::secure ? 0x50003c00u : 0x40003c00u>;
/// SPI4: SPI address block description
using spi4 = detail::Spi_<hwreg::secure ? 0x50014c00u : 0x40014c00u>;

} // namespace hw

#endif /* HWREG_HW_SPI_HPP_ */
