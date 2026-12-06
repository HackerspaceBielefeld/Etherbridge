// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: TIM2, TIM5 - TIM2 address block description

#ifndef HWREG_HW_TIM2_TIM5_HPP_
#define HWREG_HW_TIM2_TIM5_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Tim2Tim5_enums
{
/// CR1.DIR: Direction
enum class CR1_DIR_E : uint32_t
{
    Up = 0,  ///< Counter used as upcounter
    Down = 1,  ///< Counter used as downcounter
};

/// CR1.CMS: Center-aligned mode selection
enum class CR1_CMS_E : uint32_t
{
    Edge = 0,  ///< Edge-aligned mode.
    Center1 = 1,  ///< Center-aligned mode 1.
    Center2 = 2,  ///< Center-aligned mode 2.
    Center3 = 3,  ///< Center-aligned mode 3.
};

/// CR1.CKD: Clock division
enum class CR1_CKD_E : uint32_t
{
    Div1 = 0,  ///< tDTS = ttim_ker_ck
    Div2 = 1,  ///< tDTS = 2 ttim_ker_ck
    Div4 = 2,  ///< tDTS = 4 ttim_ker_ck
};
} // namespace Tim2Tim5_enums

template<uintptr_t Base>
struct Tim2Tim5_
{
    /// TIM2 control register 1
    struct CR1 : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Counter enable
        struct CEN : hwreg::Field<CR1, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CEN::val(true);
            static constexpr auto Clr = CEN::val(false);
        };

        /// Update disable
        struct UDIS : hwreg::Field<CR1, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UDIS::val(true);
            static constexpr auto Clr = UDIS::val(false);
        };

        /// Update request source
        struct URS : hwreg::Field<CR1, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = URS::val(true);
            static constexpr auto Clr = URS::val(false);
        };

        /// One-pulse mode
        struct OPM : hwreg::Field<CR1, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OPM::val(true);
            static constexpr auto Clr = OPM::val(false);
        };

        /// Direction
        struct DIR : hwreg::Field<CR1, 0x00000010u, Tim2Tim5_enums::CR1_DIR_E, hwreg::Access::ReadWrite>
        {
            using E = Tim2Tim5_enums::CR1_DIR_E;
            static constexpr auto Up = DIR::val(E::Up);
            static constexpr auto Down = DIR::val(E::Down);
        };

        /// Center-aligned mode selection
        struct CMS : hwreg::Field<CR1, 0x00000060u, Tim2Tim5_enums::CR1_CMS_E, hwreg::Access::ReadWrite>
        {
            using E = Tim2Tim5_enums::CR1_CMS_E;
            static constexpr auto Edge = CMS::val(E::Edge);
            static constexpr auto Center1 = CMS::val(E::Center1);
            static constexpr auto Center2 = CMS::val(E::Center2);
            static constexpr auto Center3 = CMS::val(E::Center3);
        };

        /// Auto-reload preload enable
        struct ARPE : hwreg::Field<CR1, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ARPE::val(true);
            static constexpr auto Clr = ARPE::val(false);
        };

        /// Clock division
        struct CKD : hwreg::Field<CR1, 0x00000300u, Tim2Tim5_enums::CR1_CKD_E, hwreg::Access::ReadWrite>
        {
            using E = Tim2Tim5_enums::CR1_CKD_E;
            static constexpr auto Div1 = CKD::val(E::Div1);
            static constexpr auto Div2 = CKD::val(E::Div2);
            static constexpr auto Div4 = CKD::val(E::Div4);
        };

        /// UIF status bit remapping
        struct UIFREMAP : hwreg::Field<CR1, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UIFREMAP::val(true);
            static constexpr auto Clr = UIFREMAP::val(false);
        };

        /// Dithering Enable
        struct DITHEN : hwreg::Field<CR1, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DITHEN::val(true);
            static constexpr auto Clr = DITHEN::val(false);
        };
    };

    /// TIM2 control register 2
    struct CR2 : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/compare DMA selection
        struct CCDS : hwreg::Field<CR2, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CCDS::val(true);
            static constexpr auto Clr = CCDS::val(false);
        };

        /// MMS[2:0]: Master mode selection
        ///   0x0: Reset - the UG bit from the TIMx_EGR register is used as trigger output (tim_trgo).
        ///   0x1: Enable - the Counter enable signal, CNT_EN, is used as trigger output (tim_trgo).
        ///   0x2: Update - The update event is selected as trigger output (tim_trgo).
        ///   0x3: Compare Pulse - The trigger output send a positive pulse when the CC1IF flag is to be set (even if it was already high), as soon as a capture or a compare match occurred (tim_trgo).
        ///   0x4: Compare - tim_oc1refc signal is used as trigger output (tim_trgo)
        ///   0x5: Compare - tim_oc2refc signal is used as trigger output (tim_trgo)
        ///   0x6: Compare - tim_oc3refc signal is used as trigger output (tim_trgo)
        ///   0x7: Compare - tim_oc4refc signal is used as trigger output (tim_trgo)
        struct MMS : hwreg::Field<CR2, 0x00000070u, uint32_t, hwreg::Access::ReadWrite> {};

        /// tim_ti1 selection
        struct TI1S : hwreg::Field<CR2, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TI1S::val(true);
            static constexpr auto Clr = TI1S::val(false);
        };

        /// MMS[3]
        struct MMS_1 : hwreg::Field<CR2, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MMS_1::val(true);
            static constexpr auto Clr = MMS_1::val(false);
        };
    };

    /// TIM2 slave mode control register
    struct SMCR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// SMS[2:0]: Slave mode selection
        ///   0x0: Slave mode disabled - if CEN = 1 then the prescaler is clocked directly by the internal clock.
        ///   0x1: Encoder mode 1 - Counter counts up/down on tim_ti1fp1 edge depending on tim_ti2fp2 level.
        ///   0x2: Encoder mode 2 - Counter counts up/down on tim_ti2fp2 edge depending on tim_ti1fp1 level.
        ///   0x3: Encoder mode 3 - Counter counts up/down on both tim_ti1fp1 and tim_ti2fp2 edges depending on the level of the other input.
        ///   0x4: Reset Mode - Rising edge of the selected trigger input (tim_trgi) reinitializes the counter and generates an update of the registers.
        ///   0x5: Gated Mode - The counter clock is enabled when the trigger input (tim_trgi) is high.
        ///   0x6: Trigger Mode - The counter starts at a rising edge of the trigger tim_trgi (but it is not reset).
        ///   0x7: External Clock Mode 1 - Rising edges of the selected trigger (tim_trgi) clock the counter.
        struct SMS : hwreg::Field<SMCR, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// OCREF clear selection
        struct OCCS : hwreg::Field<SMCR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OCCS::val(true);
            static constexpr auto Clr = OCCS::val(false);
        };

        /// TS[2:0]: Trigger selection
        ///   0x0: Internal trigger 0 (tim_itr0)
        ///   0x1: Internal trigger 1 (tim_itr1)
        ///   0x2: Internal trigger 2 (tim_itr2)
        ///   0x3: Internal trigger 3 (tim_itr3)
        ///   0x4: tim_ti1 edge detector (tim_ti1f_ed)
        ///   0x5: Filtered timer input 1 (tim_ti1fp1)
        ///   0x6: Filtered timer input 2 (tim_ti2fp2)
        ///   0x7: External trigger input (tim_etrf)
        struct TS : hwreg::Field<SMCR, 0x00000070u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Master/Slave mode
        struct MSM : hwreg::Field<SMCR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MSM::val(true);
            static constexpr auto Clr = MSM::val(false);
        };

        /// External trigger filter
        ///   0x0: No filter, sampling is done at fDTS
        ///   0x1: fSAMPLING=ftim_ker_ck, N=2
        ///   0x2: fSAMPLING=ftim_ker_ck, N=4
        ///   0x3: fSAMPLING=ftim_ker_ck, N=8
        ///   0x4: fSAMPLING=fDTS/2, N=6
        ///   0x5: fSAMPLING=fDTS/2, N=8
        ///   0x6: fSAMPLING=fDTS/4, N=6
        ///   0x7: fSAMPLING=fDTS/4, N=8
        ///   0x8: fSAMPLING=fDTS/8, N=6
        ///   0x9: fSAMPLING=fDTS/8, N=8
        ///   0xa: fSAMPLING=fDTS/16, N=5
        ///   0xb: fSAMPLING=fDTS/16, N=6
        ///   0xc: fSAMPLING=fDTS/16, N=8
        ///   0xd: fSAMPLING=fDTS/32, N=5
        ///   0xe: fSAMPLING=fDTS/32, N=6
        ///   0xf: fSAMPLING=fDTS/32, N=8
        struct ETF : hwreg::Field<SMCR, 0x00000f00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// External trigger prescaler
        ///   0x0: Prescaler OFF
        ///   0x1: tim_etrp frequency divided by 2
        ///   0x2: tim_etrp frequency divided by 4
        ///   0x3: tim_etrp frequency divided by 8
        struct ETPS : hwreg::Field<SMCR, 0x00003000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// External clock enable
        struct ECE : hwreg::Field<SMCR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ECE::val(true);
            static constexpr auto Clr = ECE::val(false);
        };

        /// External trigger polarity
        struct ETP : hwreg::Field<SMCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETP::val(true);
            static constexpr auto Clr = ETP::val(false);
        };

        /// Slave mode selection When external signals are selected the active edge of the trigger signal (tim_trgi) is linked to the polarity selected on the external input (see Input Control register and Control Register description. Note: The gated mode must not be used if tim_ti1f_ed is selected as the trigger input (TS=00100). Indeed, tim_ti1f_ed outputs 1 pulse for each transition on tim_ti1f, whereas the gated mode checks the level of the trigger signal. Note: The clock of the slave peripherals (timer, ADC, ...) receiving the tim_trgo signal must be enabled prior to receive events from the master timer, and the clock frequency (prescaler) must not be changed on-the-fly while triggers are received from the master timer.
        struct SMS_1 : hwreg::Field<SMCR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SMS_1::val(true);
            static constexpr auto Clr = SMS_1::val(false);
        };

        /// Trigger selection This bit-field selects the trigger input to be used to synchronize the counter. Others: Reserved See for product specific implementation details. Note: These bits must be changed only when they are not used (e.g. when SMS=000) to avoid wrong edge detections at the transition.
        ///   0x0: Internal trigger 0 (tim_itr0)
        ///   0x1: Internal trigger 1 (tim_itr1)
        ///   0x2: Internal trigger 2 (tim_itr2)
        ///   0x3: Internal trigger 3 (tim_itr3)
        struct TS_1 : hwreg::Field<SMCR, 0x00300000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SMS preload enable
        struct SMSPE : hwreg::Field<SMCR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SMSPE::val(true);
            static constexpr auto Clr = SMSPE::val(false);
        };

        /// SMS preload source
        struct SMSPS : hwreg::Field<SMCR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SMSPS::val(true);
            static constexpr auto Clr = SMSPS::val(false);
        };
    };

    /// TIM2 DMA/Interrupt enable register
    struct DIER : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Update interrupt enable
        struct UIE : hwreg::Field<DIER, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UIE::val(true);
            static constexpr auto Clr = UIE::val(false);
        };

        /// Capture/Compare 1 interrupt enable
        struct CC1IE : hwreg::Field<DIER, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1IE::val(true);
            static constexpr auto Clr = CC1IE::val(false);
        };

        /// Capture/Compare 2 interrupt enable
        struct CC2IE : hwreg::Field<DIER, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2IE::val(true);
            static constexpr auto Clr = CC2IE::val(false);
        };

        /// Capture/Compare 3 interrupt enable
        struct CC3IE : hwreg::Field<DIER, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3IE::val(true);
            static constexpr auto Clr = CC3IE::val(false);
        };

        /// Capture/Compare 4 interrupt enable
        struct CC4IE : hwreg::Field<DIER, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4IE::val(true);
            static constexpr auto Clr = CC4IE::val(false);
        };

        /// Trigger interrupt enable
        struct TIE : hwreg::Field<DIER, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIE::val(true);
            static constexpr auto Clr = TIE::val(false);
        };

        /// Update DMA request enable
        struct UDE : hwreg::Field<DIER, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UDE::val(true);
            static constexpr auto Clr = UDE::val(false);
        };

        /// Capture/Compare 1 DMA request enable
        struct CC1DE : hwreg::Field<DIER, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1DE::val(true);
            static constexpr auto Clr = CC1DE::val(false);
        };

        /// Capture/Compare 2 DMA request enable
        struct CC2DE : hwreg::Field<DIER, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2DE::val(true);
            static constexpr auto Clr = CC2DE::val(false);
        };

        /// Capture/Compare 3 DMA request enable
        struct CC3DE : hwreg::Field<DIER, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3DE::val(true);
            static constexpr auto Clr = CC3DE::val(false);
        };

        /// Capture/Compare 4 DMA request enable
        struct CC4DE : hwreg::Field<DIER, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4DE::val(true);
            static constexpr auto Clr = CC4DE::val(false);
        };

        /// Trigger DMA request enable
        struct TDE : hwreg::Field<DIER, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TDE::val(true);
            static constexpr auto Clr = TDE::val(false);
        };

        /// Index interrupt enable
        struct IDXIE : hwreg::Field<DIER, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IDXIE::val(true);
            static constexpr auto Clr = IDXIE::val(false);
        };

        /// Direction change interrupt enable
        struct DIRIE : hwreg::Field<DIER, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DIRIE::val(true);
            static constexpr auto Clr = DIRIE::val(false);
        };

        /// Index error interrupt enable
        struct IERRIE : hwreg::Field<DIER, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IERRIE::val(true);
            static constexpr auto Clr = IERRIE::val(false);
        };

        /// Transition error interrupt enable
        struct TERRIE : hwreg::Field<DIER, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TERRIE::val(true);
            static constexpr auto Clr = TERRIE::val(false);
        };
    };

    /// TIM2 status register
    struct SR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite, true, 0x00f01e5fu>
    {
        /// Update interrupt flag
        struct UIF : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UIF::val(true);
            static constexpr auto Clr = UIF::val(false);
        };

        /// Capture/compare 1 interrupt flag
        struct CC1IF : hwreg::Field<SR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1IF::val(true);
            static constexpr auto Clr = CC1IF::val(false);
        };

        /// Capture/Compare 2 interrupt flag
        struct CC2IF : hwreg::Field<SR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2IF::val(true);
            static constexpr auto Clr = CC2IF::val(false);
        };

        /// Capture/Compare 3 interrupt flag
        struct CC3IF : hwreg::Field<SR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3IF::val(true);
            static constexpr auto Clr = CC3IF::val(false);
        };

        /// Capture/Compare 4 interrupt flag
        struct CC4IF : hwreg::Field<SR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4IF::val(true);
            static constexpr auto Clr = CC4IF::val(false);
        };

        /// Trigger interrupt flag
        struct TIF : hwreg::Field<SR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIF::val(true);
            static constexpr auto Clr = TIF::val(false);
        };

        /// Capture/Compare 1 overcapture flag
        struct CC1OF : hwreg::Field<SR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1OF::val(true);
            static constexpr auto Clr = CC1OF::val(false);
        };

        /// Capture/compare 2 overcapture flag
        struct CC2OF : hwreg::Field<SR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2OF::val(true);
            static constexpr auto Clr = CC2OF::val(false);
        };

        /// Capture/Compare 3 overcapture flag
        struct CC3OF : hwreg::Field<SR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3OF::val(true);
            static constexpr auto Clr = CC3OF::val(false);
        };

        /// Capture/Compare 4 overcapture flag
        struct CC4OF : hwreg::Field<SR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4OF::val(true);
            static constexpr auto Clr = CC4OF::val(false);
        };

        /// Index interrupt flag
        struct IDXF : hwreg::Field<SR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IDXF::val(true);
            static constexpr auto Clr = IDXF::val(false);
        };

        /// Direction change interrupt flag
        struct DIRF : hwreg::Field<SR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DIRF::val(true);
            static constexpr auto Clr = DIRF::val(false);
        };

        /// Index error interrupt flag
        struct IERRF : hwreg::Field<SR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IERRF::val(true);
            static constexpr auto Clr = IERRF::val(false);
        };

        /// Transition error interrupt flag
        struct TERRF : hwreg::Field<SR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TERRF::val(true);
            static constexpr auto Clr = TERRF::val(false);
        };
    };

    /// TIM2 event generation register
    struct EGR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Update generation
        struct UG : hwreg::Field<EGR, 0x00000001u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = UG::val(true);
            static constexpr auto Clr = UG::val(false);
        };

        /// Capture/compare 1 generation
        struct CC1G : hwreg::Field<EGR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CC1G::val(true);
            static constexpr auto Clr = CC1G::val(false);
        };

        /// Capture/compare 2 generation
        struct CC2G : hwreg::Field<EGR, 0x00000004u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CC2G::val(true);
            static constexpr auto Clr = CC2G::val(false);
        };

        /// Capture/compare 3 generation
        struct CC3G : hwreg::Field<EGR, 0x00000008u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CC3G::val(true);
            static constexpr auto Clr = CC3G::val(false);
        };

        /// Capture/compare 4 generation
        struct CC4G : hwreg::Field<EGR, 0x00000010u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CC4G::val(true);
            static constexpr auto Clr = CC4G::val(false);
        };

        /// Trigger generation
        struct TG : hwreg::Field<EGR, 0x00000040u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = TG::val(true);
            static constexpr auto Clr = TG::val(false);
        };
    };

    /// TIM2 capture/compare mode register 1
    struct CCMR1 : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/Compare 1 selection
        ///   0x0: CC1 channel is configured as output
        ///   0x1: CC1 channel is configured as input, tim_ic1 is mapped on tim_ti1
        ///   0x2: CC1 channel is configured as input, tim_ic1 is mapped on tim_ti2
        ///   0x3: CC1 channel is configured as input, tim_ic1 is mapped on tim_trc.
        struct CC1S : hwreg::Field<CCMR1, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 1 prescaler
        ///   0x0: no prescaler, capture is done each time an edge is detected on the capture input
        ///   0x1: capture is done once every 2 events
        ///   0x2: capture is done once every 4 events
        ///   0x3: capture is done once every 8 events
        struct IC1PSC : hwreg::Field<CCMR1, 0x0000000cu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 1 filter
        ///   0x0: No filter, sampling is done at fDTS
        ///   0x1: fSAMPLING=ftim_ker_ck, N=2
        ///   0x2: fSAMPLING=ftim_ker_ck, N=4
        ///   0x3: fSAMPLING=ftim_ker_ck, N=8
        ///   0x4: fSAMPLING=fDTS/2, N=6
        ///   0x5: fSAMPLING=fDTS/2, N=8
        ///   0x6: fSAMPLING=fDTS/4, N=6
        ///   0x7: fSAMPLING=fDTS/4, N=8
        ///   0x8: fSAMPLING=fDTS/8, N=6
        ///   0x9: fSAMPLING=fDTS/8, N=8
        ///   0xa: fSAMPLING=fDTS/16, N=5
        ///   0xb: fSAMPLING=fDTS/16, N=6
        ///   0xc: fSAMPLING=fDTS/16, N=8
        ///   0xd: fSAMPLING=fDTS/32, N=5
        ///   0xe: fSAMPLING=fDTS/32, N=6
        ///   0xf: fSAMPLING=fDTS/32, N=8
        struct IC1F : hwreg::Field<CCMR1, 0x000000f0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Capture/compare 2 selection
        ///   0x0: CC2 channel is configured as output.
        ///   0x1: CC2 channel is configured as input, tim_ic2 is mapped on tim_ti2.
        ///   0x2: CC2 channel is configured as input, tim_ic2 is mapped on tim_ti1.
        ///   0x3: CC2 channel is configured as input, tim_ic2 is mapped on tim_trc.
        struct CC2S : hwreg::Field<CCMR1, 0x00000300u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 2 prescaler
        struct IC2PSC : hwreg::Field<CCMR1, 0x00000c00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 2 filter
        struct IC2F : hwreg::Field<CCMR1, 0x0000f000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 capture/compare mode register 1
    struct CCMR1_ALTERNATE1 : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/Compare 1 selection
        ///   0x0: CC1 channel is configured as output.
        ///   0x1: CC1 channel is configured as input, tim_ic1 is mapped on tim_ti1.
        ///   0x2: CC1 channel is configured as input, tim_ic1 is mapped on tim_ti2.
        ///   0x3: CC1 channel is configured as input, tim_ic1 is mapped on tim_trc.
        struct CC1S : hwreg::Field<CCMR1_ALTERNATE1, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 1 fast enable
        struct OC1FE : hwreg::Field<CCMR1_ALTERNATE1, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC1FE::val(true);
            static constexpr auto Clr = OC1FE::val(false);
        };

        /// Output compare 1 preload enable
        struct OC1PE : hwreg::Field<CCMR1_ALTERNATE1, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC1PE::val(true);
            static constexpr auto Clr = OC1PE::val(false);
        };

        /// OC1M[2:0]: Output compare 1 mode
        ///   0x0: Frozen - The comparison between the output compare register TIMx_CCR1 and the counter TIMx_CNT has no effect on the outputs.
        ///   0x1: Set channel 1 to active level on match.
        ///   0x2: Set channel 1 to inactive level on match.
        ///   0x3: Toggle - tim_oc1ref toggles when TIMx_CNT=TIMx_CCR1.
        ///   0x4: Force inactive level - tim_oc1ref is forced low.
        ///   0x5: Force active level - tim_oc1ref is forced high.
        ///   0x6: PWM mode 1 - In upcounting, channel 1 is active as long as TIMx_CNTless thanTIMx_CCR1 else inactive.
        ///   0x7: PWM mode 2 - In upcounting, channel 1 is inactive as long as TIMx_CNTless thanTIMx_CCR1 else active.
        struct OC1M : hwreg::Field<CCMR1_ALTERNATE1, 0x00000070u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 1 clear enable
        struct OC1CE : hwreg::Field<CCMR1_ALTERNATE1, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC1CE::val(true);
            static constexpr auto Clr = OC1CE::val(false);
        };

        /// Capture/Compare 2 selection
        ///   0x0: CC2 channel is configured as output
        ///   0x1: CC2 channel is configured as input, tim_ic2 is mapped on tim_ti2
        ///   0x2: CC2 channel is configured as input, tim_ic2 is mapped on tim_ti1
        ///   0x3: CC2 channel is configured as input, tim_ic2 is mapped on tim_trc.
        struct CC2S : hwreg::Field<CCMR1_ALTERNATE1, 0x00000300u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 2 fast enable
        struct OC2FE : hwreg::Field<CCMR1_ALTERNATE1, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC2FE::val(true);
            static constexpr auto Clr = OC2FE::val(false);
        };

        /// Output compare 2 preload enable
        struct OC2PE : hwreg::Field<CCMR1_ALTERNATE1, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC2PE::val(true);
            static constexpr auto Clr = OC2PE::val(false);
        };

        /// OC2M[2:0]: Output compare 2 mode
        struct OC2M : hwreg::Field<CCMR1_ALTERNATE1, 0x00007000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 2 clear enable
        struct OC2CE : hwreg::Field<CCMR1_ALTERNATE1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC2CE::val(true);
            static constexpr auto Clr = OC2CE::val(false);
        };

        /// OC1M[3]
        struct OC1M_1 : hwreg::Field<CCMR1_ALTERNATE1, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC1M_1::val(true);
            static constexpr auto Clr = OC1M_1::val(false);
        };

        /// OC2M[3]
        struct OC2M_1 : hwreg::Field<CCMR1_ALTERNATE1, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC2M_1::val(true);
            static constexpr auto Clr = OC2M_1::val(false);
        };
    };

    /// TIM2 capture/compare mode register 2
    struct CCMR2 : hwreg::Reg<Base + 0x01cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/Compare 3 selection
        ///   0x0: CC3 channel is configured as output
        ///   0x1: CC3 channel is configured as input, tim_ic3 is mapped on tim_ti3
        ///   0x2: CC3 channel is configured as input, tim_ic3 is mapped on tim_ti4
        ///   0x3: CC3 channel is configured as input, tim_ic3 is mapped on tim_trc.
        struct CC3S : hwreg::Field<CCMR2, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 3 prescaler
        struct IC3PSC : hwreg::Field<CCMR2, 0x0000000cu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 3 filter
        struct IC3F : hwreg::Field<CCMR2, 0x000000f0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Capture/Compare 4 selection
        ///   0x0: CC4 channel is configured as output
        ///   0x1: CC4 channel is configured as input, tim_ic4 is mapped on tim_ti4
        ///   0x2: CC4 channel is configured as input, tim_ic4 is mapped on tim_ti3
        ///   0x3: CC4 channel is configured as input, tim_ic4 is mapped on tim_trc.
        struct CC4S : hwreg::Field<CCMR2, 0x00000300u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 4 prescaler
        struct IC4PSC : hwreg::Field<CCMR2, 0x00000c00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Input capture 4 filter
        struct IC4F : hwreg::Field<CCMR2, 0x0000f000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 capture/compare mode register 2
    struct CCMR2_ALTERNATE1 : hwreg::Reg<Base + 0x01cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/Compare 3 selection
        ///   0x0: CC3 channel is configured as output
        ///   0x1: CC3 channel is configured as input, tim_ic3 is mapped on tim_ti3
        ///   0x2: CC3 channel is configured as input, tim_ic3 is mapped on tim_ti4
        ///   0x3: CC3 channel is configured as input, tim_ic3 is mapped on tim_trc.
        struct CC3S : hwreg::Field<CCMR2_ALTERNATE1, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 3 fast enable
        struct OC3FE : hwreg::Field<CCMR2_ALTERNATE1, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC3FE::val(true);
            static constexpr auto Clr = OC3FE::val(false);
        };

        /// Output compare 3 preload enable
        struct OC3PE : hwreg::Field<CCMR2_ALTERNATE1, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC3PE::val(true);
            static constexpr auto Clr = OC3PE::val(false);
        };

        /// OC3M[2:0]: Output compare 3 mode
        struct OC3M : hwreg::Field<CCMR2_ALTERNATE1, 0x00000070u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 3 clear enable
        struct OC3CE : hwreg::Field<CCMR2_ALTERNATE1, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC3CE::val(true);
            static constexpr auto Clr = OC3CE::val(false);
        };

        /// Capture/Compare 4 selection
        ///   0x0: CC4 channel is configured as output
        ///   0x1: CC4 channel is configured as input, tim_ic4 is mapped on tim_ti4
        ///   0x2: CC4 channel is configured as input, tim_ic4 is mapped on tim_ti3
        ///   0x3: CC4 channel is configured as input, tim_ic4 is mapped on tim_trc.
        struct CC4S : hwreg::Field<CCMR2_ALTERNATE1, 0x00000300u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 4 fast enable
        struct OC4FE : hwreg::Field<CCMR2_ALTERNATE1, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC4FE::val(true);
            static constexpr auto Clr = OC4FE::val(false);
        };

        /// Output compare 4 preload enable
        struct OC4PE : hwreg::Field<CCMR2_ALTERNATE1, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC4PE::val(true);
            static constexpr auto Clr = OC4PE::val(false);
        };

        /// OC4M[2:0]: Output compare 4 mode
        struct OC4M : hwreg::Field<CCMR2_ALTERNATE1, 0x00007000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Output compare 4 clear enable
        struct OC4CE : hwreg::Field<CCMR2_ALTERNATE1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC4CE::val(true);
            static constexpr auto Clr = OC4CE::val(false);
        };

        /// OC3M[3]
        struct OC3M_1 : hwreg::Field<CCMR2_ALTERNATE1, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC3M_1::val(true);
            static constexpr auto Clr = OC3M_1::val(false);
        };

        /// OC4M[3]
        struct OC4M_1 : hwreg::Field<CCMR2_ALTERNATE1, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OC4M_1::val(true);
            static constexpr auto Clr = OC4M_1::val(false);
        };
    };

    /// TIM2 capture/compare enable register
    struct CCER : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/Compare 1 output enable.
        struct CC1E : hwreg::Field<CCER, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1E::val(true);
            static constexpr auto Clr = CC1E::val(false);
        };

        /// Capture/Compare 1 output Polarity.
        struct CC1P : hwreg::Field<CCER, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1P::val(true);
            static constexpr auto Clr = CC1P::val(false);
        };

        /// Capture/Compare 1 output Polarity.
        struct CC1NP : hwreg::Field<CCER, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC1NP::val(true);
            static constexpr auto Clr = CC1NP::val(false);
        };

        /// Capture/Compare 2 output enable.
        struct CC2E : hwreg::Field<CCER, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2E::val(true);
            static constexpr auto Clr = CC2E::val(false);
        };

        /// Capture/Compare 2 output Polarity.
        struct CC2P : hwreg::Field<CCER, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2P::val(true);
            static constexpr auto Clr = CC2P::val(false);
        };

        /// Capture/Compare 2 output Polarity.
        struct CC2NP : hwreg::Field<CCER, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC2NP::val(true);
            static constexpr auto Clr = CC2NP::val(false);
        };

        /// Capture/Compare 3 output enable.
        struct CC3E : hwreg::Field<CCER, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3E::val(true);
            static constexpr auto Clr = CC3E::val(false);
        };

        /// Capture/Compare 3 output Polarity.
        struct CC3P : hwreg::Field<CCER, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3P::val(true);
            static constexpr auto Clr = CC3P::val(false);
        };

        /// Capture/Compare 3 output Polarity.
        struct CC3NP : hwreg::Field<CCER, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC3NP::val(true);
            static constexpr auto Clr = CC3NP::val(false);
        };

        /// Capture/Compare 4 output enable.
        struct CC4E : hwreg::Field<CCER, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4E::val(true);
            static constexpr auto Clr = CC4E::val(false);
        };

        /// Capture/Compare 4 output Polarity.
        struct CC4P : hwreg::Field<CCER, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4P::val(true);
            static constexpr auto Clr = CC4P::val(false);
        };

        /// Capture/Compare 4 output Polarity.
        struct CC4NP : hwreg::Field<CCER, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CC4NP::val(true);
            static constexpr auto Clr = CC4NP::val(false);
        };
    };

    /// TIM2 counter
    struct CNT : hwreg::Reg<Base + 0x024u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Least significant part of counter value
        struct VALUE : hwreg::Field<CNT, 0x7fffffffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Value depends on IUFREMAP in TIMx_CR1.
        struct UIFCPY_CNT : hwreg::Field<CNT, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UIFCPY_CNT::val(true);
            static constexpr auto Clr = UIFCPY_CNT::val(false);
        };
    };

    /// TIM2 prescaler
    struct PSC : hwreg::Reg<Base + 0x028u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Prescaler: counter clock = timer kernel clock / value (1..65536), takes effect at the next update event
        struct VALUE : hwreg::Field<PSC, 0x0000ffffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 65536>, -1> {};
    };

    /// TIM2 auto-reload register
    struct ARR : hwreg::Reg<Base + 0x02cu, 0xffffffffu, hwreg::Access::ReadWrite>
    {
        /// Auto-reload value
        struct VALUE : hwreg::Field<ARR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 capture/compare register 1
    struct CCR1 : hwreg::Reg<Base + 0x034u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/compare 1 value
        struct VALUE : hwreg::Field<CCR1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 capture/compare register 2
    struct CCR2 : hwreg::Reg<Base + 0x038u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/compare 2 value
        struct VALUE : hwreg::Field<CCR2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 capture/compare register 3
    struct CCR3 : hwreg::Reg<Base + 0x03cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/compare 3 value
        struct VALUE : hwreg::Field<CCR3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 capture/compare register 4
    struct CCR4 : hwreg::Reg<Base + 0x040u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Capture/compare 4 value
        struct VALUE : hwreg::Field<CCR4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 timer encoder control register
    struct ECR : hwreg::Reg<Base + 0x058u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Index enable
        struct IE : hwreg::Field<ECR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IE::val(true);
            static constexpr auto Clr = IE::val(false);
        };

        /// Index direction
        ///   0x0: Index resets the counter whatever the direction
        ///   0x1: Index resets the counter when up-counting only
        ///   0x2: Index resets the counter when down-counting only
        struct IDIR : hwreg::Field<ECR, 0x00000006u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Index blanking
        ///   0x0: Index always active
        ///   0x1: Index disabled hen tim_ti3 input is active, as per CC3P bitfield
        ///   0x2: Index disabled when tim_ti4 input is active, as per CC4P bitfield
        struct IBLK : hwreg::Field<ECR, 0x00000018u, uint32_t, hwreg::Access::ReadWrite> {};

        /// First index
        struct FIDX : hwreg::Field<ECR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FIDX::val(true);
            static constexpr auto Clr = FIDX::val(false);
        };

        /// Index positioning
        ///   0x0: Index resets the counter when AB = 00
        ///   0x1: Index resets the counter when AB = 01
        ///   0x2: Index resets the counter when AB = 10
        ///   0x3: Index resets the counter when AB = 11
        struct IPOS : hwreg::Field<ECR, 0x000000c0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Pulse width
        struct PW : hwreg::Field<ECR, 0x00ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Pulse width prescaler
        struct PWPRSC : hwreg::Field<ECR, 0x07000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 timer input selection register
    struct TISEL : hwreg::Reg<Base + 0x05cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Selects tim_ti1[15:0] input
        ///   0x0: tim_ti1_in0: TIMx_CH1
        ///   0x1: tim_ti1_in1
        ///   0xf: tim_ti1_in15
        struct TI1SEL : hwreg::Field<TISEL, 0x0000000fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Selects tim_ti2[15:0] input
        ///   0x0: tim_ti2_in0: TIMx_CH2
        ///   0x1: tim_ti2_in1
        ///   0xf: tim_ti2_in15
        struct TI2SEL : hwreg::Field<TISEL, 0x00000f00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Selects tim_ti3[15:0] input
        ///   0x0: tim_ti3_in0: TIMx_CH3
        ///   0x1: tim_ti3_in1
        ///   0xf: tim_ti3_in15
        struct TI3SEL : hwreg::Field<TISEL, 0x000f0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Selects tim_ti4[15:0] input
        ///   0x0: tim_ti4_in0: TIMx_CH4
        ///   0x1: tim_ti4_in1
        ///   0xf: tim_ti4_in15
        struct TI4SEL : hwreg::Field<TISEL, 0x0f000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 alternate function register 1
    struct AF1 : hwreg::Reg<Base + 0x060u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// etr_in source selection
        ///   0x0: tim_etr0: TIMx_ETR input
        ///   0x1: tim_etr1
        ///   0xf: tim_etr15
        struct ETRSEL : hwreg::Field<AF1, 0x0003c000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 alternate function register 2
    struct AF2 : hwreg::Reg<Base + 0x064u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// ocref_clr source selection
        ///   0x0: tim_ocref_clr0
        ///   0x1: tim_ocref_clr1
        ///   0x7: tim_ocref_clr7
        struct OCRSEL : hwreg::Field<AF2, 0x00070000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 DMA control register
    struct DCR : hwreg::Reg<Base + 0x3dcu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// DMA base address
        ///   0x0: TIMx_CR1,
        ///   0x1: TIMx_CR2,
        ///   0x2: TIMx_SMCR,
        struct DBA : hwreg::Field<DCR, 0x0000001fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// DMA burst length
        ///   0x0: 1 transfer
        ///   0x1: 2 transfers
        ///   0x2: 3 transfers
        ///   0x1a: 26 transfers
        struct DBL : hwreg::Field<DCR, 0x00001f00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// DMA burst source selection
        ///   0x1: Update
        ///   0x2: CC1
        ///   0x3: CC2
        ///   0x4: CC3
        ///   0x5: CC4
        ///   0x6: COM
        ///   0x7: Trigger
        struct DBSS : hwreg::Field<DCR, 0x000f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// TIM2 DMA address for full transfer
    struct DMAR : hwreg::Reg<Base + 0x3e0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// DMA register for burst accesses
        struct DMAB : hwreg::Field<DMAR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };
};
} // namespace detail

/// TIM2: TIM2 address block description
using tim2 = detail::Tim2Tim5_<hwreg::secure ? 0x50000000u : 0x40000000u>;
/// TIM5: TIM5 address block description
using tim5 = detail::Tim2Tim5_<hwreg::secure ? 0x50000c00u : 0x40000c00u>;

} // namespace hw

#endif /* HWREG_HW_TIM2_TIM5_HPP_ */
