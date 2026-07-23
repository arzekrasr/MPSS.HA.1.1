/*-*-iu-*-*/

.file  "iu_custom_vectors.S"

#include "iu.h"
#include "iu_core.h"
#include "nvic_drv.h"

.text


  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_SW_EVENT_IRQ, sw_events_Handler); //1

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_IPA_0_IRQ, ipa0Int_Handler); //2
 
  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_IPA_1_IRQ, ipa1Int_Handler); //3

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_IPA_2_IRQ, ipa2Int_Handler); //4

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_IPA_3_IRQ, ipa3Int_Handler); //5

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_QMB_READ_IRQ, qmbReadInt_Handler); //6

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_QMB_WRITE_IRQ, qmbWriteInt_Handler); //7

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_TIMER_0_IRQ, SysTick_Handler); //8

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_TIMER_1_IRQ, ut_Timer1Int_hdlr); //9

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_TIMER_2_IRQ, ut_Timer2Int_hdlr); //10

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_TIMER_3_IRQ, ut_Timer3Int_hdlr); //11

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_TIMER_4_IRQ, ut_Timer4Int_hdlr); //12

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_0_IRQ, ucMailbox_0_Int_Handler); //13

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_1_IRQ, ucMailbox_1_Int_Handler); //14

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_2_IRQ, ucMailbox_2_Int_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_3_IRQ, ucMailbox_3_Int_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_4_IRQ, ucMailboxInt_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_5_IRQ, ucMailboxInt_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_6_IRQ, ucMailboxInt_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_7_IRQ, ucMailboxInt_Handler);

  /* #define NVIC_DRV_GSI_IRQ         21     //IU Priority: 21  */
  IU_ISR_INSTALL_POSTCLR( NVIC_DRV_GSI_IRQ, GSI_Int_Hdlr);
  
