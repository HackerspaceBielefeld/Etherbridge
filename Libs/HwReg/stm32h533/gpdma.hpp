// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: GPDMA, GPDMA2 - GPDMA register block

#ifndef HWREG_HW_GPDMA_HPP_
#define HWREG_HW_GPDMA_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Gpdma_enums
{
/// CR.PRIO: priority level of the channel x GPDMA transfer versus others
enum class CR_PRIO_E : uint32_t
{
    LowWeightLow = 0,  ///< low priority, low weight
    LowWeightMid = 1,  ///< low priority, mid weight
    LowWeightHigh = 2,  ///< low priority, high weight
    High = 3,  ///< high priority
};

/// TR1.SDW_LOG2: binary logarithm of the source data width of a burst in bytes
enum class TR1_SDW_LOG2_E : uint32_t
{
    Byte = 0,  ///< byte
    HalfWord = 1,  ///< half-word (2 bytes)
    Word = 2,  ///< word (4 bytes)
};

/// TR1.SAP: source allocated port
enum class TR1_SAP_E : uint32_t
{
    Port0 = 0,  ///< port 0 (AHB) allocated
    Port1 = 1,  ///< port 1 (AHB) allocated
};

/// TR1.DDW_LOG2: binary logarithm of the destination data width of a burst, in bytes
enum class TR1_DDW_LOG2_E : uint32_t
{
    Byte = 0,  ///< byte
    HalfWord = 1,  ///< half-word (2 bytes)
    Word = 2,  ///< word (4 bytes)
};

/// TR1.DAP: destination allocated port
enum class TR1_DAP_E : uint32_t
{
    Port0 = 0,  ///< port 0 (AHB) allocated
    Port1 = 1,  ///< port 1 (AHB) allocated
};

/// TR2.TRIGM: trigger mode
enum class TR2_TRIGM_E : uint32_t
{
    Block = 0,  ///< at block level: the first burst read of each block transfer is conditioned by one hit trigger (channel x (x = 6 to 7), for each block if a 2D/repeated block is configured with GPDMA_CxBR1.
    Block2D = 1,  ///< channel x (x = 0 to 5), same as 00; channel x (x = 6 to 7), at 2D/repeated block level.
    Link = 2,  ///< at link level: a LLI link transfer is conditioned by one hit trigger.
    Burst = 3,  ///< at programmed burst level: If SWREQ = 1, each programmed burst read is conditioned by one hit trigger.
};

/// TR2.TRIGPOL: trigger event polarity
enum class TR2_TRIGPOL_E : uint32_t
{
    None = 0,  ///< no trigger (masked trigger event)
    Rising = 1,  ///< trigger on the rising edge
    Falling = 2,  ///< trigger on the falling edge
};

/// TR2.TCEM: transfer complete event mode
enum class TR2_TCEM_E : uint32_t
{
    Block = 0,  ///< at block level (when GPDMA_CxBR1.
    Block2D = 1,  ///< channel x (x = 0 to 5), same as 00, channel x (x = 6 to 7), at 2D/repeated block level (when GPDMA_CxBR1.
    LinkedListItem = 2,  ///< at LLI level: the complete transfer event is generated at the end of the LLI transfer, including the update of the LLI if any.
    Channel = 3,  ///< at channel level: the complete transfer event is generated at the end of the last LLI transfer.
};
} // namespace Gpdma_enums

/// GPDMA Channel (channels 0..5), Base = channel base address
template<uintptr_t Base>
struct GpdmaChannel_
{
    /// GPDMA channel 0 linked-list base address register
    struct LBAR : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// linked-list base address of GPDMA channel x
        struct LBA : hwreg::Field<LBAR, 0xffff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 0 flag clear register
    struct FCR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// transfer complete flag clear
        struct TCF : hwreg::Field<FCR, 0x00000100u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TCF::val(true);
            static constexpr auto Clr = TCF::val(false);
        };

        /// half transfer flag clear
        struct HTF : hwreg::Field<FCR, 0x00000200u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = HTF::val(true);
            static constexpr auto Clr = HTF::val(false);
        };

        /// data transfer error flag clear
        struct DTEF : hwreg::Field<FCR, 0x00000400u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = DTEF::val(true);
            static constexpr auto Clr = DTEF::val(false);
        };

        /// update link transfer error flag clear
        struct ULEF : hwreg::Field<FCR, 0x00000800u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = ULEF::val(true);
            static constexpr auto Clr = ULEF::val(false);
        };

        /// user setting error flag clear
        struct USEF : hwreg::Field<FCR, 0x00001000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = USEF::val(true);
            static constexpr auto Clr = USEF::val(false);
        };

        /// completed suspension flag clear
        struct SUSPF : hwreg::Field<FCR, 0x00002000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = SUSPF::val(true);
            static constexpr auto Clr = SUSPF::val(false);
        };

        /// trigger overrun flag clear
        struct TOF : hwreg::Field<FCR, 0x00004000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TOF::val(true);
            static constexpr auto Clr = TOF::val(false);
        };
    };

    /// GPDMA channel 0 status register
    struct SR : hwreg::Reg<Base + 0x010u, 0x00000001u, hwreg::Access::ReadOnly>
    {
        /// idle flag
        struct IDLEF : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IDLEF::is(true);
            static constexpr auto Clr = IDLEF::is(false);
        };

        /// transfer complete flag
        struct TCF : hwreg::Field<SR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TCF::is(true);
            static constexpr auto Clr = TCF::is(false);
        };

        /// half transfer flag
        struct HTF : hwreg::Field<SR, 0x00000200u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HTF::is(true);
            static constexpr auto Clr = HTF::is(false);
        };

        /// data transfer error flag
        struct DTEF : hwreg::Field<SR, 0x00000400u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DTEF::is(true);
            static constexpr auto Clr = DTEF::is(false);
        };

        /// update link transfer error flag
        struct ULEF : hwreg::Field<SR, 0x00000800u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ULEF::is(true);
            static constexpr auto Clr = ULEF::is(false);
        };

        /// user setting error flag
        struct USEF : hwreg::Field<SR, 0x00001000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = USEF::is(true);
            static constexpr auto Clr = USEF::is(false);
        };

        /// completed suspension flag
        struct SUSPF : hwreg::Field<SR, 0x00002000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SUSPF::is(true);
            static constexpr auto Clr = SUSPF::is(false);
        };

        /// trigger overrun flag
        struct TOF : hwreg::Field<SR, 0x00004000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TOF::is(true);
            static constexpr auto Clr = TOF::is(false);
        };

        /// monitored FIFO level
        struct FIFOL : hwreg::Field<SR, 0x00ff0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// GPDMA channel 0 control register
    struct CR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// enable
        struct EN : hwreg::Field<CR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EN::val(true);
            static constexpr auto Clr = EN::val(false);
        };

        /// reset
        struct RESET : hwreg::Field<CR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = RESET::val(true);
            static constexpr auto Clr = RESET::val(false);
        };

        /// suspend
        struct SUSP : hwreg::Field<CR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SUSP::val(true);
            static constexpr auto Clr = SUSP::val(false);
        };

        /// transfer complete interrupt enable
        struct TCIE : hwreg::Field<CR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCIE::val(true);
            static constexpr auto Clr = TCIE::val(false);
        };

        /// half transfer complete interrupt enable
        struct HTIE : hwreg::Field<CR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HTIE::val(true);
            static constexpr auto Clr = HTIE::val(false);
        };

        /// data transfer error interrupt enable
        struct DTEIE : hwreg::Field<CR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DTEIE::val(true);
            static constexpr auto Clr = DTEIE::val(false);
        };

        /// update link transfer error interrupt enable
        struct ULEIE : hwreg::Field<CR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ULEIE::val(true);
            static constexpr auto Clr = ULEIE::val(false);
        };

        /// user setting error interrupt enable
        struct USEIE : hwreg::Field<CR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USEIE::val(true);
            static constexpr auto Clr = USEIE::val(false);
        };

        /// completed suspension interrupt enable
        struct SUSPIE : hwreg::Field<CR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SUSPIE::val(true);
            static constexpr auto Clr = SUSPIE::val(false);
        };

        /// trigger overrun interrupt enable
        struct TOIE : hwreg::Field<CR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TOIE::val(true);
            static constexpr auto Clr = TOIE::val(false);
        };

        /// Link step mode
        struct LSM : hwreg::Field<CR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSM::val(true);
            static constexpr auto Clr = LSM::val(false);
        };

        /// linked-list allocated port
        struct LAP : hwreg::Field<CR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LAP::val(true);
            static constexpr auto Clr = LAP::val(false);
        };

        /// priority level of the channel x GPDMA transfer versus others
        struct PRIO : hwreg::Field<CR, 0x00c00000u, Gpdma_enums::CR_PRIO_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::CR_PRIO_E;
            static constexpr auto LowWeightLow = PRIO::val(E::LowWeightLow);
            static constexpr auto LowWeightMid = PRIO::val(E::LowWeightMid);
            static constexpr auto LowWeightHigh = PRIO::val(E::LowWeightHigh);
            static constexpr auto High = PRIO::val(E::High);
        };
    };

    /// GPDMA channel 0 transfer register 1
    struct TR1 : hwreg::Reg<Base + 0x040u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// binary logarithm of the source data width of a burst in bytes
        struct SDW_LOG2 : hwreg::Field<TR1, 0x00000003u, Gpdma_enums::TR1_SDW_LOG2_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_SDW_LOG2_E;
            static constexpr auto Byte = SDW_LOG2::val(E::Byte);
            static constexpr auto HalfWord = SDW_LOG2::val(E::HalfWord);
            static constexpr auto Word = SDW_LOG2::val(E::Word);
        };

        /// source incrementing burst
        struct SINC : hwreg::Field<TR1, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SINC::val(true);
            static constexpr auto Clr = SINC::val(false);
        };

        /// Source burst length in beats (1..64)
        struct SBL_1 : hwreg::Field<TR1, 0x000003f0u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 64>, -1> {};

        /// padding/alignment mode
        ///   0x0: source data is transferred as right aligned, padded with 0s up to the destination data width
        ///   0x1: source data is transferred as right aligned, sign extended up to the destination data width
        ///   0x2: successive source data are FIFO queued and packed at the destination data width, in a left (LSB) to right (MSB) order (named little endian), before a destination transfer
        ///   0x3: successive source data are FIFO queued and packed at the destination data width, in a left (LSB) to right (MSB) order (named little endian), before a destination transfer
        struct PAM : hwreg::Field<TR1, 0x00001800u, uint32_t, hwreg::Access::ReadWrite> {};

        /// source byte exchange within the unaligned half-word of each source word
        struct SBX : hwreg::Field<TR1, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SBX::val(true);
            static constexpr auto Clr = SBX::val(false);
        };

        /// source allocated port
        struct SAP : hwreg::Field<TR1, 0x00004000u, Gpdma_enums::TR1_SAP_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_SAP_E;
            static constexpr auto Port0 = SAP::val(E::Port0);
            static constexpr auto Port1 = SAP::val(E::Port1);
        };

        /// security attribute of the GPDMA transfer from the source
        struct SSEC : hwreg::Field<TR1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSEC::val(true);
            static constexpr auto Clr = SSEC::val(false);
        };

        /// binary logarithm of the destination data width of a burst, in bytes
        struct DDW_LOG2 : hwreg::Field<TR1, 0x00030000u, Gpdma_enums::TR1_DDW_LOG2_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_DDW_LOG2_E;
            static constexpr auto Byte = DDW_LOG2::val(E::Byte);
            static constexpr auto HalfWord = DDW_LOG2::val(E::HalfWord);
            static constexpr auto Word = DDW_LOG2::val(E::Word);
        };

        /// destination incrementing burst
        struct DINC : hwreg::Field<TR1, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DINC::val(true);
            static constexpr auto Clr = DINC::val(false);
        };

        /// Destination burst length in beats (1..64)
        struct DBL_1 : hwreg::Field<TR1, 0x03f00000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 64>, -1> {};

        /// destination byte exchange
        struct DBX : hwreg::Field<TR1, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBX::val(true);
            static constexpr auto Clr = DBX::val(false);
        };

        /// destination half-word exchange
        struct DHX : hwreg::Field<TR1, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DHX::val(true);
            static constexpr auto Clr = DHX::val(false);
        };

        /// destination allocated port
        struct DAP : hwreg::Field<TR1, 0x40000000u, Gpdma_enums::TR1_DAP_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_DAP_E;
            static constexpr auto Port0 = DAP::val(E::Port0);
            static constexpr auto Port1 = DAP::val(E::Port1);
        };

        /// security attribute of the GPDMA transfer to the destination
        struct DSEC : hwreg::Field<TR1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DSEC::val(true);
            static constexpr auto Clr = DSEC::val(false);
        };
    };

    /// GPDMA channel 0 transfer register 2
    struct TR2 : hwreg::Reg<Base + 0x044u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Hardware request (RM0481 Table 134), ignored with SWREQ = 1
        struct REQSEL : hwreg::Field<TR2, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// software request
        struct SWREQ : hwreg::Field<TR2, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SWREQ::val(true);
            static constexpr auto Clr = SWREQ::val(false);
        };

        /// destination hardware request
        struct DREQ : hwreg::Field<TR2, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DREQ::val(true);
            static constexpr auto Clr = DREQ::val(false);
        };

        /// Block hardware request
        struct BREQ : hwreg::Field<TR2, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BREQ::val(true);
            static constexpr auto Clr = BREQ::val(false);
        };

        /// Hardware request in peripheral flow control mode
        struct PFREQ : hwreg::Field<TR2, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PFREQ::val(true);
            static constexpr auto Clr = PFREQ::val(false);
        };

        /// trigger mode
        struct TRIGM : hwreg::Field<TR2, 0x0000c000u, Gpdma_enums::TR2_TRIGM_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR2_TRIGM_E;
            static constexpr auto Block = TRIGM::val(E::Block);
            static constexpr auto Block2D = TRIGM::val(E::Block2D);
            static constexpr auto Link = TRIGM::val(E::Link);
            static constexpr auto Burst = TRIGM::val(E::Burst);
        };

        /// trigger event input selection
        struct TRIGSEL : hwreg::Field<TR2, 0x003f0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// trigger event polarity
        struct TRIGPOL : hwreg::Field<TR2, 0x03000000u, Gpdma_enums::TR2_TRIGPOL_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR2_TRIGPOL_E;
            static constexpr auto None = TRIGPOL::val(E::None);
            static constexpr auto Rising = TRIGPOL::val(E::Rising);
            static constexpr auto Falling = TRIGPOL::val(E::Falling);
        };

        /// transfer complete event mode
        struct TCEM : hwreg::Field<TR2, 0xc0000000u, Gpdma_enums::TR2_TCEM_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR2_TCEM_E;
            static constexpr auto Block = TCEM::val(E::Block);
            static constexpr auto Block2D = TCEM::val(E::Block2D);
            static constexpr auto LinkedListItem = TCEM::val(E::LinkedListItem);
            static constexpr auto Channel = TCEM::val(E::Channel);
        };
    };

    /// GPDMA channel 0 block register 1
    struct BR1 : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Block size in bytes (multiple of the source data width), counts down during the transfer
        struct BNDT : hwreg::Field<BR1, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 0 source address register
    struct SAR : hwreg::Reg<Base + 0x04cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// source address
        struct SA : hwreg::Field<SAR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 0 destination address register
    struct DAR : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// destination address
        struct DA : hwreg::Field<DAR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 0 linked-list address register
    struct LLR : hwreg::Reg<Base + 0x07cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// pointer (16-bit low-significant address) to the next linked-list data structure
        struct LA : hwreg::Field<LLR, 0x0000fffcu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Update GPDMA_CxLLR register from memory
        struct ULL : hwreg::Field<LLR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ULL::val(true);
            static constexpr auto Clr = ULL::val(false);
        };

        /// Update GPDMA_CxDAR register from memory
        struct UDA : hwreg::Field<LLR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UDA::val(true);
            static constexpr auto Clr = UDA::val(false);
        };

        /// update GPDMA_CxSAR from memory
        struct USA : hwreg::Field<LLR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USA::val(true);
            static constexpr auto Clr = USA::val(false);
        };

        /// Update GPDMA_CxBR1 from memory
        struct UB1 : hwreg::Field<LLR, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UB1::val(true);
            static constexpr auto Clr = UB1::val(false);
        };

        /// Update GPDMA_CxTR2 from memory
        struct UT2 : hwreg::Field<LLR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UT2::val(true);
            static constexpr auto Clr = UT2::val(false);
        };

        /// Update GPDMA_CxTR1 from memory
        struct UT1 : hwreg::Field<LLR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UT1::val(true);
            static constexpr auto Clr = UT1::val(false);
        };
    };
};

/// GPDMA Channel2D (channels 6..7), Base = channel base address
template<uintptr_t Base>
struct GpdmaChannel2D_
{
    /// GPDMA channel 6 linked-list base address register
    struct LBAR : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// linked-list base address of GPDMA channel x
        struct LBA : hwreg::Field<LBAR, 0xffff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 6 flag clear register
    struct FCR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// transfer complete flag clear
        struct TCF : hwreg::Field<FCR, 0x00000100u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TCF::val(true);
            static constexpr auto Clr = TCF::val(false);
        };

        /// half transfer flag clear
        struct HTF : hwreg::Field<FCR, 0x00000200u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = HTF::val(true);
            static constexpr auto Clr = HTF::val(false);
        };

        /// data transfer error flag clear
        struct DTEF : hwreg::Field<FCR, 0x00000400u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = DTEF::val(true);
            static constexpr auto Clr = DTEF::val(false);
        };

        /// update link transfer error flag clear
        struct ULEF : hwreg::Field<FCR, 0x00000800u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = ULEF::val(true);
            static constexpr auto Clr = ULEF::val(false);
        };

        /// user setting error flag clear
        struct USEF : hwreg::Field<FCR, 0x00001000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = USEF::val(true);
            static constexpr auto Clr = USEF::val(false);
        };

        /// completed suspension flag clear
        struct SUSPF : hwreg::Field<FCR, 0x00002000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = SUSPF::val(true);
            static constexpr auto Clr = SUSPF::val(false);
        };

        /// trigger overrun flag clear
        struct TOF : hwreg::Field<FCR, 0x00004000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TOF::val(true);
            static constexpr auto Clr = TOF::val(false);
        };
    };

    /// GPDMA channel 6 status register
    struct SR : hwreg::Reg<Base + 0x010u, 0x00000001u, hwreg::Access::ReadOnly>
    {
        /// idle flag
        struct IDLEF : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IDLEF::is(true);
            static constexpr auto Clr = IDLEF::is(false);
        };

        /// transfer complete flag
        struct TCF : hwreg::Field<SR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TCF::is(true);
            static constexpr auto Clr = TCF::is(false);
        };

        /// half transfer flag
        struct HTF : hwreg::Field<SR, 0x00000200u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HTF::is(true);
            static constexpr auto Clr = HTF::is(false);
        };

        /// data transfer error flag
        struct DTEF : hwreg::Field<SR, 0x00000400u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DTEF::is(true);
            static constexpr auto Clr = DTEF::is(false);
        };

        /// update link transfer error flag
        struct ULEF : hwreg::Field<SR, 0x00000800u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ULEF::is(true);
            static constexpr auto Clr = ULEF::is(false);
        };

        /// user setting error flag
        struct USEF : hwreg::Field<SR, 0x00001000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = USEF::is(true);
            static constexpr auto Clr = USEF::is(false);
        };

        /// completed suspension flag
        struct SUSPF : hwreg::Field<SR, 0x00002000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SUSPF::is(true);
            static constexpr auto Clr = SUSPF::is(false);
        };

        /// trigger overrun flag
        struct TOF : hwreg::Field<SR, 0x00004000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TOF::is(true);
            static constexpr auto Clr = TOF::is(false);
        };

        /// monitored FIFO level
        struct FIFOL : hwreg::Field<SR, 0x00ff0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// GPDMA channel 6 control register
    struct CR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// enable
        struct EN : hwreg::Field<CR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EN::val(true);
            static constexpr auto Clr = EN::val(false);
        };

        /// reset
        struct RESET : hwreg::Field<CR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = RESET::val(true);
            static constexpr auto Clr = RESET::val(false);
        };

        /// suspend
        struct SUSP : hwreg::Field<CR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SUSP::val(true);
            static constexpr auto Clr = SUSP::val(false);
        };

        /// transfer complete interrupt enable
        struct TCIE : hwreg::Field<CR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TCIE::val(true);
            static constexpr auto Clr = TCIE::val(false);
        };

        /// half transfer complete interrupt enable
        struct HTIE : hwreg::Field<CR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HTIE::val(true);
            static constexpr auto Clr = HTIE::val(false);
        };

        /// data transfer error interrupt enable
        struct DTEIE : hwreg::Field<CR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DTEIE::val(true);
            static constexpr auto Clr = DTEIE::val(false);
        };

        /// update link transfer error interrupt enable
        struct ULEIE : hwreg::Field<CR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ULEIE::val(true);
            static constexpr auto Clr = ULEIE::val(false);
        };

        /// user setting error interrupt enable
        struct USEIE : hwreg::Field<CR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USEIE::val(true);
            static constexpr auto Clr = USEIE::val(false);
        };

        /// completed suspension interrupt enable
        struct SUSPIE : hwreg::Field<CR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SUSPIE::val(true);
            static constexpr auto Clr = SUSPIE::val(false);
        };

        /// trigger overrun interrupt enable
        struct TOIE : hwreg::Field<CR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TOIE::val(true);
            static constexpr auto Clr = TOIE::val(false);
        };

        /// Link step mode
        struct LSM : hwreg::Field<CR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSM::val(true);
            static constexpr auto Clr = LSM::val(false);
        };

        /// linked-list allocated port
        struct LAP : hwreg::Field<CR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LAP::val(true);
            static constexpr auto Clr = LAP::val(false);
        };

        /// priority level of the channel x GPDMA transfer versus others
        struct PRIO : hwreg::Field<CR, 0x00c00000u, Gpdma_enums::CR_PRIO_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::CR_PRIO_E;
            static constexpr auto LowWeightLow = PRIO::val(E::LowWeightLow);
            static constexpr auto LowWeightMid = PRIO::val(E::LowWeightMid);
            static constexpr auto LowWeightHigh = PRIO::val(E::LowWeightHigh);
            static constexpr auto High = PRIO::val(E::High);
        };
    };

    /// GPDMA channel 6 transfer register 1
    struct TR1 : hwreg::Reg<Base + 0x040u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// binary logarithm of the source data width of a burst in bytes
        struct SDW_LOG2 : hwreg::Field<TR1, 0x00000003u, Gpdma_enums::TR1_SDW_LOG2_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_SDW_LOG2_E;
            static constexpr auto Byte = SDW_LOG2::val(E::Byte);
            static constexpr auto HalfWord = SDW_LOG2::val(E::HalfWord);
            static constexpr auto Word = SDW_LOG2::val(E::Word);
        };

        /// source incrementing burst
        struct SINC : hwreg::Field<TR1, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SINC::val(true);
            static constexpr auto Clr = SINC::val(false);
        };

        /// Source burst length in beats (1..64)
        struct SBL_1 : hwreg::Field<TR1, 0x000003f0u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 64>, -1> {};

        /// padding/alignment mode
        ///   0x0: source data is transferred as right aligned, padded with 0s up to the destination data width
        ///   0x1: source data is transferred as right aligned, sign extended up to the destination data width
        ///   0x2: successive source data are FIFO queued and packed at the destination data width, in a left (LSB) to right (MSB) order (named little endian), before a destination transfer
        ///   0x3: successive source data are FIFO queued and packed at the destination data width, in a left (LSB) to right (MSB) order (named little endian), before a destination transfer
        struct PAM : hwreg::Field<TR1, 0x00001800u, uint32_t, hwreg::Access::ReadWrite> {};

        /// source byte exchange within the unaligned half-word of each source word
        struct SBX : hwreg::Field<TR1, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SBX::val(true);
            static constexpr auto Clr = SBX::val(false);
        };

        /// source allocated port
        struct SAP : hwreg::Field<TR1, 0x00004000u, Gpdma_enums::TR1_SAP_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_SAP_E;
            static constexpr auto Port0 = SAP::val(E::Port0);
            static constexpr auto Port1 = SAP::val(E::Port1);
        };

        /// security attribute of the GPDMA transfer from the source
        struct SSEC : hwreg::Field<TR1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SSEC::val(true);
            static constexpr auto Clr = SSEC::val(false);
        };

        /// binary logarithm of the destination data width of a burst, in bytes
        struct DDW_LOG2 : hwreg::Field<TR1, 0x00030000u, Gpdma_enums::TR1_DDW_LOG2_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_DDW_LOG2_E;
            static constexpr auto Byte = DDW_LOG2::val(E::Byte);
            static constexpr auto HalfWord = DDW_LOG2::val(E::HalfWord);
            static constexpr auto Word = DDW_LOG2::val(E::Word);
        };

        /// destination incrementing burst
        struct DINC : hwreg::Field<TR1, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DINC::val(true);
            static constexpr auto Clr = DINC::val(false);
        };

        /// Destination burst length in beats (1..64)
        struct DBL_1 : hwreg::Field<TR1, 0x03f00000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 64>, -1> {};

        /// destination byte exchange
        struct DBX : hwreg::Field<TR1, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBX::val(true);
            static constexpr auto Clr = DBX::val(false);
        };

        /// destination half-word exchange
        struct DHX : hwreg::Field<TR1, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DHX::val(true);
            static constexpr auto Clr = DHX::val(false);
        };

        /// destination allocated port
        struct DAP : hwreg::Field<TR1, 0x40000000u, Gpdma_enums::TR1_DAP_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR1_DAP_E;
            static constexpr auto Port0 = DAP::val(E::Port0);
            static constexpr auto Port1 = DAP::val(E::Port1);
        };

        /// security attribute of the GPDMA transfer to the destination
        struct DSEC : hwreg::Field<TR1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DSEC::val(true);
            static constexpr auto Clr = DSEC::val(false);
        };
    };

    /// GPDMA channel 6 transfer register 2
    struct TR2 : hwreg::Reg<Base + 0x044u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Hardware request (RM0481 Table 134), ignored with SWREQ = 1
        struct REQSEL : hwreg::Field<TR2, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// software request
        struct SWREQ : hwreg::Field<TR2, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SWREQ::val(true);
            static constexpr auto Clr = SWREQ::val(false);
        };

        /// destination hardware request
        struct DREQ : hwreg::Field<TR2, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DREQ::val(true);
            static constexpr auto Clr = DREQ::val(false);
        };

        /// Block hardware request
        struct BREQ : hwreg::Field<TR2, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BREQ::val(true);
            static constexpr auto Clr = BREQ::val(false);
        };

        /// Hardware request in peripheral flow control mode
        struct PFREQ : hwreg::Field<TR2, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PFREQ::val(true);
            static constexpr auto Clr = PFREQ::val(false);
        };

        /// trigger mode
        struct TRIGM : hwreg::Field<TR2, 0x0000c000u, Gpdma_enums::TR2_TRIGM_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR2_TRIGM_E;
            static constexpr auto Block = TRIGM::val(E::Block);
            static constexpr auto Block2D = TRIGM::val(E::Block2D);
            static constexpr auto Link = TRIGM::val(E::Link);
            static constexpr auto Burst = TRIGM::val(E::Burst);
        };

        /// trigger event input selection
        struct TRIGSEL : hwreg::Field<TR2, 0x003f0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// trigger event polarity
        struct TRIGPOL : hwreg::Field<TR2, 0x03000000u, Gpdma_enums::TR2_TRIGPOL_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR2_TRIGPOL_E;
            static constexpr auto None = TRIGPOL::val(E::None);
            static constexpr auto Rising = TRIGPOL::val(E::Rising);
            static constexpr auto Falling = TRIGPOL::val(E::Falling);
        };

        /// transfer complete event mode
        struct TCEM : hwreg::Field<TR2, 0xc0000000u, Gpdma_enums::TR2_TCEM_E, hwreg::Access::ReadWrite>
        {
            using E = Gpdma_enums::TR2_TCEM_E;
            static constexpr auto Block = TCEM::val(E::Block);
            static constexpr auto Block2D = TCEM::val(E::Block2D);
            static constexpr auto LinkedListItem = TCEM::val(E::LinkedListItem);
            static constexpr auto Channel = TCEM::val(E::Channel);
        };
    };

    /// GPDMA channel 6 alternate block register 1
    struct BR1 : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Block size in bytes (multiple of the source data width), counts down during the transfer
        struct BNDT : hwreg::Field<BR1, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Block repeat counter
        struct BRC : hwreg::Field<BR1, 0x07ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// source address decrement
        struct SDEC : hwreg::Field<BR1, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SDEC::val(true);
            static constexpr auto Clr = SDEC::val(false);
        };

        /// destination address decrement
        struct DDEC : hwreg::Field<BR1, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DDEC::val(true);
            static constexpr auto Clr = DDEC::val(false);
        };

        /// Block repeat source address decrement
        struct BRSDEC : hwreg::Field<BR1, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BRSDEC::val(true);
            static constexpr auto Clr = BRSDEC::val(false);
        };

        /// Block repeat destination address decrement
        struct BRDDEC : hwreg::Field<BR1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BRDDEC::val(true);
            static constexpr auto Clr = BRDDEC::val(false);
        };
    };

    /// GPDMA channel 6 source address register
    struct SAR : hwreg::Reg<Base + 0x04cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// source address
        struct SA : hwreg::Field<SAR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 6 destination address register
    struct DAR : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// destination address
        struct DA : hwreg::Field<DAR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 6 transfer register 3
    struct TR3 : hwreg::Reg<Base + 0x054u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// source address offset increment
        struct SAO : hwreg::Field<TR3, 0x00001fffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// destination address offset increment
        struct DAO : hwreg::Field<TR3, 0x1fff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 6 block register 2
    struct BR2 : hwreg::Reg<Base + 0x058u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Block repeated source address offset
        struct BRSAO : hwreg::Field<BR2, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Block repeated destination address offset
        struct BRDAO : hwreg::Field<BR2, 0xffff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// GPDMA channel 6 alternate linked-list address register
    struct LLR : hwreg::Reg<Base + 0x07cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// pointer (16-bit low-significant address) to the next linked-list data structure
        struct LA : hwreg::Field<LLR, 0x0000fffcu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Update GPDMA_CxLLR register from memory
        struct ULL : hwreg::Field<LLR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ULL::val(true);
            static constexpr auto Clr = ULL::val(false);
        };

        /// Update GPDMA_CxBR2 from memory
        struct UB2 : hwreg::Field<LLR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UB2::val(true);
            static constexpr auto Clr = UB2::val(false);
        };

        /// Update GPDMA_CxTR3 from memory
        struct UT3 : hwreg::Field<LLR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UT3::val(true);
            static constexpr auto Clr = UT3::val(false);
        };

        /// Update GPDMA_CxDAR register from memory
        struct UDA : hwreg::Field<LLR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UDA::val(true);
            static constexpr auto Clr = UDA::val(false);
        };

        /// update GPDMA_CxSAR from memory
        struct USA : hwreg::Field<LLR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USA::val(true);
            static constexpr auto Clr = USA::val(false);
        };

        /// Update GPDMA_CxBR1 from memory
        struct UB1 : hwreg::Field<LLR, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UB1::val(true);
            static constexpr auto Clr = UB1::val(false);
        };

        /// Update GPDMA_CxTR2 from memory
        struct UT2 : hwreg::Field<LLR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UT2::val(true);
            static constexpr auto Clr = UT2::val(false);
        };

        /// Update GPDMA_CxTR1 from memory
        struct UT1 : hwreg::Field<LLR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UT1::val(true);
            static constexpr auto Clr = UT1::val(false);
        };
    };
};

template<uintptr_t Base>
struct Gpdma_
{
    /// GPDMA secure configuration register
    struct SECCFGR : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// secure state of channel x [index 0..7]
        struct SEC : hwreg::IndexedField<SECCFGR, 0x00000001u, 1, 8, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<SECCFGR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 7, "SECCFGR.SEC: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPDMA privileged configuration register
    struct PRIVCFGR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// privileged state of channel x [index 0..7]
        struct PRIV : hwreg::IndexedField<PRIVCFGR, 0x00000001u, 1, 8, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<PRIVCFGR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 7, "PRIVCFGR.PRIV: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPDMA configuration lock register
    struct RCFGLOCKR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// lock the configuration of GPDMA_SECCFGR. [index 0..7]
        struct LOCK : hwreg::IndexedField<RCFGLOCKR, 0x00000001u, 1, 8, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<RCFGLOCKR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 7, "RCFGLOCKR.LOCK: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPDMA nonsecure masked interrupt status register
    struct MISR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// masked interrupt status of channel x [index 0..7]
        struct MIS : hwreg::IndexedField<MISR, 0x00000001u, 1, 8, 0, bool, hwreg::Access::ReadOnly>
        {
            template<uint8_t I>
            struct at : hwreg::Field<MISR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadOnly>
            {
                static_assert(I <= 7, "MISR.MIS: index out of range");
                static constexpr auto Set = at::is(true);
                static constexpr auto Clr = at::is(false);
            };
        };
    };

    /// GPDMA secure masked interrupt status register
    struct SMISR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// masked interrupt status of the secure channel x [index 0..7]
        struct MIS : hwreg::IndexedField<SMISR, 0x00000001u, 1, 8, 0, bool, hwreg::Access::ReadOnly>
        {
            template<uint8_t I>
            struct at : hwreg::Field<SMISR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadOnly>
            {
                static_assert(I <= 7, "SMISR.MIS: index out of range");
                static constexpr auto Set = at::is(true);
                static constexpr auto Clr = at::is(false);
            };
        };
    };

    // Channels: fixed aliases, and ch<N> for an index given as template argument
    using C0 = GpdmaChannel_<Base + 0x050u>;
    using C1 = GpdmaChannel_<Base + 0x0d0u>;
    using C2 = GpdmaChannel_<Base + 0x150u>;
    using C3 = GpdmaChannel_<Base + 0x1d0u>;
    using C4 = GpdmaChannel_<Base + 0x250u>;
    using C5 = GpdmaChannel_<Base + 0x2d0u>;
    using C6 = GpdmaChannel2D_<Base + 0x350u>;
    using C7 = GpdmaChannel2D_<Base + 0x3d0u>;

    template<uint8_t N>
    struct ChannelAt_
    {
        static_assert(N <= 7, "GPDMA: channel index out of range");
        using type = std::conditional_t<(N <= 5), GpdmaChannel_<Base + 0x050u + N * 0x80u>, GpdmaChannel2D_<Base + 0x050u + N * 0x80u>>;
    };

    template<uint8_t N>
    using ch = typename ChannelAt_<N>::type;
};
} // namespace detail

/// GPDMA: GPDMA register block
using gpdma1 = detail::Gpdma_<hwreg::secure ? 0x50020000u : 0x40020000u>;
/// GPDMA2: GPDMA register block
using gpdma2 = detail::Gpdma_<hwreg::secure ? 0x50021000u : 0x40021000u>;

} // namespace hw

#endif /* HWREG_HW_GPDMA_HPP_ */
