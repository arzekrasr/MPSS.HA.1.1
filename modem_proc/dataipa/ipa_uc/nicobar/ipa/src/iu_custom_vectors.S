/*-*-iu-*-*/

.file  "iu_custom_vectors.S"

#include "iu.h"
#include "iu_core.h"
#include "nvic_drv.h"

.text

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_IPA_3_IRQ, ipa3Int_Handler); //3
  
  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_IPA_0_IRQ, ipa0Int_Handler); //2

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_QMB_READ_IRQ, qmbReadInt_Handler); //6

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_QMB_WRITE_IRQ, qmbWriteInt_Handler); //7

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_0_IRQ, ucMailbox_0_Int_Handler); //13

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_1_IRQ, ucMailbox_1_Int_Handler); //14

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_2_IRQ, ucMailbox_2_Int_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_3_IRQ, ucMailbox_3_Int_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_4_IRQ, ucMailboxInt_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_5_IRQ, ucMailboxInt_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_6_IRQ, ucMailboxInt_Handler);

  IU_ISR_INSTALL_POSTCLR(NVIC_DRV_MBOX_7_IRQ, ucMailboxInt_Handler);

