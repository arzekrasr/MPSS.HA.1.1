/*=========================================================================*//**
    @file  ipa.h

    @brief Interface with the IPA Hardware
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef IPA_H_
#define IPA_H_

#include "global_defs.h"
#include "nvic_drv.h"

//**********************************************************************************************************************************************/
// IPA HW RAM Mem Map                                                                                                                           /
//**********************************************************************************************************************************************/
// ---------------------------------------------------------------------------------------------------------------------------------------------|
//       |Macro                           |  Start Address  |  Region Size          |Notes                                                      |
// ---------------------------------------------------------------------------------------------------------------------------------------------|
#define  IPA_RAM_UC_MEM_ADDR_LAST            0x27b65C00     // 0x0004 (4)     Bytes | The last 32-bit word in DRAM region                       |
#define  IPA_HW_RAM_GSI_RING_ADDR_END        0x27B65BFC     // 0x0004 (4)     Bytes | The last 32-bit word in GSI TR/ER region                  |
#define  IPA_HW_RAM_GSI_RING_WDI_TR_ER_END   0x27B65BFC     // N/A                  | Marker for last 32-bit word in WDI TRs and ER             |
#define  IPA_HW_RAM_GSI_RING_ADDR_START      0x27B65400     // 0x800  (2048)  Bytes | The first 32-bit word in GSI TR/ER region                 |
//       IPA_IPA_UC_DRAM_START               0x27b64000     // 0x1400 (5120)  Bytes | uC DRAM                                                   |
// ---------------------------------------------------------------------------------------------------------------------------------------------|

#define IPA_DL_CONSUMER_PIPE_ID         6

#define IPA_EOT_COAL_TIMER_TRSH_CNT     2   //counting in units of 0.5ms. Coalescing EOTs for 1ms
#define IPA_EOT_COAL_TIMER_TRSH_IN_MS   IPA_EOT_COAL_TIMER_TRSH_CNT/2
#define IPA_EOT_COAL_CNTR_TRSH_CNT      31  //Only 5 bits (Bits 12:8) available. So max is 31. Also this is per EE and not per pipe

extern boolean  gIsEOTCoalEnabled;

/**
 * @brief   IRQ Handler for IPA3 Interrupt 
*/
void ipa3Int_Handler(void) __irq;

#ifdef UC_FEATURE_XLAT
void sw_events_Handler(void)  __irq;
#endif
/**
 * @brief   initialize IPA
*/
PRAGMA_PLACE_CODE_IN_DRAM
inline void IPA_Init(void)
{
#ifdef UC_ENABLE_EOT_COAL
   uint32_t val;

   //Enable IPA -> uC Interrupt
   //Note: There is no EE to indicate IPA HW. So to get IRQ from IPA into uC, 
   //enable bit 1 in UC_IPA_INT_EN_n, where n is the uC EE
   HWIO_OUTI(IPA_UC_IPA_INT_EN_n, HAL_EE_UC ,2);

   //Config EOT Coal for timer and counter based threshold
   HWIO_OUTI(IPA_IRQ_EOT_COAL_CFG_EE_n, HAL_EE_UC, 
            (((IPA_EOT_COAL_CNTR_TRSH_CNT << HWIO_SHFT(IPA_IRQ_EOT_COAL_CFG_EE_n, COUNTER_THRSH)) & HWIO_FMSK(IPA_IRQ_EOT_COAL_CFG_EE_n, COUNTER_THRSH)) |
            ((IPA_EOT_COAL_TIMER_TRSH_CNT << HWIO_SHFT(IPA_IRQ_EOT_COAL_CFG_EE_n, TIMER_THRSH)) & HWIO_FMSK(IPA_IRQ_EOT_COAL_CFG_EE_n, TIMER_THRSH))) );

   //Enable EOT_COAL_IRQ
   val = HWIO_INI(IPA_IRQ_EN_EE_n, HAL_EE_UC);
   HWIO_OUTI(IPA_IRQ_EN_EE_n, HAL_EE_UC, 
             (val | (1 << HWIO_SHFT(IPA_IRQ_EN_EE_n, EOT_COAL_IRQ_EN))));

   NVIC_ClearIrq(NVIC_DRV_IPA_3_IRQ);
   NVIC_EnableIrq(NVIC_DRV_IPA_3_IRQ);
#endif //UC_ENABLE_EOT_COAL

   //Enable uC DAP port
   HWIO_OUTM(IPA_DEBUG_DATA_SEL, HWIO_IPA_DEBUG_DATA_SEL_UC_DAP_EN_BMSK,(1<<HWIO_IPA_DEBUG_DATA_SEL_UC_DAP_EN_SHFT));
}

/**
 * @brief   Enable EOT Coal for the mentioned BAM pipe
 *
 * @param   nPipe         The number of pipe. 
*/
#ifdef UC_ENABLE_EOT_COAL
inline void IPA_EnableEOTCoal(uint8_t nPipe)
{
   uint32_t val;

   val = HWIO_INI(IPA_IRQ_SRCS_MSK_EE_n, HAL_EE_UC);
   HWIO_OUTI(IPA_IRQ_SRCS_MSK_EE_n, HAL_EE_UC, (val | (1 << nPipe)));
}
#endif //UC_ENABLE_EOT_COAL

#endif /* IPA_H_ */
