/*=========================================================================*//**
    @file  doorbell.cpp

    @brief Implements the doorbell driver
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "doorbell.h"
#include "mhi.h"
#include "nvic_drv.h"
#include "notif_mgr.h"
#include "ipa_hw_interface_i.h"

#ifdef UC_FEATURE_POWER_COLLAPSE
#include "ipa_power_collapse_uc.h"
#endif /* UC_FEATURE_POWER_COLLAPSE */

#ifdef UC_FEATURE_ZIP
#include "zip_proc.h"
#endif /* UC_FEATURE_ZIP */

#ifdef UC_FEATURE_REG_WRITE_WA
#include "cpu_comm.h"
#endif /* UC_FEATURE_REG_WRITE_WA */

#ifdef GSI_MSI_WA
#include "gsi.h"
#endif /* GSI_MSI_WA */
/*------------------------------------------------------------------------------------
                           Current Doorbell Allocation
                           ~~~~~~~~~~~~~~~~~~~~~~~~~~~
   ----------------------------------------------------------------------------------
   |    DB #      |             CLIENT          | MBOXIntHdlr | 'm' Val |  'n' Val  |
   ----------------------------------------------------------------------------------
   | DB  0 - 13   | MHI HW TR                   |     0       |     0   |   0 - 13  |
   | DB 14 - 15   | IPA Async MemCpy            |     0       |     0   |  14 - 15  |
   ----------------------------------------------------------------------------------
   | DB 16 - 31   | MHI HW ER                   |     1       |     0   |  16 - 31  |
   |                                     (or)                                       |
   | DB 16        | PC Save/Clk Gate            |     1       |     0   |     16    |
   | DB 17        | PC Save/Clk Gate Resp       |     1       |     0   |     17    |
   | DB 18        | Clk UnGate Req              |     1       |     0   |     18    |
   | DB 19-21     | Q6 Zip                      |     1       |     0   |  19 - 21  |
   | DB 22        | Q6 Zip Reserved             |     1       |     0   |     22    |
   | DB 23        | CPU Comm Req                |     1       |     0   |     23    |
   | DB 24        | GSI MSI                     |     1       |     0   |     24    |
   | DB 25-31     |  --- Unused ---             |     1       |     0   |  25 - 31  |
   ----------------------------------------------------------------------------------
   | DB 32 - 47   |  --- Unused ---             |     2       |     1   |   0 - 15  |
   ----------------------------------------------------------------------------------
   | DB 48 - 51   | WDI                         |     3       |     1   |  16 - 19  |
   | DB 52 - 63   |  --- Unused ---             |     3       |     1   |  20 - 31  |
   ----------------------------------------------------------------------------------
   | DB 64 - 127  |  --- Disabled ---           |     -       |     -   |     -     |
   ----------------------------------------------------------------------------------
 
-------------------------------------------------------------------------------------*/

// Implementation assumes channels and event ring are mapped to IPA doorbell by following order:
// first ipa channel (gFirstChannelId)     -> mapped to doorbell 0
// second ipa channel (gFirstChannelId+1)    -> mapped to doorbell 1
// ...
// last ipa channel (gFirstChannelId+7)      -> mapped to doorbell 7
// first ipa event ring (gFirstEventRIngId)  -> mapped to doorbell 16
// first ipa event ring (gFirstEventRIngId+1)  -> mapped to doorbell 17
// ...
// last ipa event ring (gFirstEventRIngId+7)    -> mapped to doorbell 23

#define DOORBELL_FIRST_IPA_CHANNEL_DOORBELL                    0
#define DOORBELL_FIRST_IPA_EVENT_RING_DOORBELL                 16

#define MBOX_GROUP_0                                           0
#define MBOX_GROUP_1                                           1
#define MBOX_GROUP_3                                           3                    
#define MBOX_MAX_GROUPS                                        4

#define DOORBELL_MBOX_REG_NUM_TO_MBOX_ADDR_OFFSET(mboxGroup, hChannel)      ((MBOX_MAX_REG_PER_GROUP*mboxGroup) + hChannel) * 4
#define DOORBELL_BASE_ADDRESS								    0x5F00

#define DOORBELL_MAILBOX_ENABLE_VECTOR                         0x00004015 //enable odd mailboxes( This way we enable interrupt only in 32LSBs of 64b doorbell) 
                                                                          //only for the first 3 channels since uC only supports 2 channels + 1 DPL channel
                                                                          //and Mbox 14 for DMA
#define DOORBELL_MAILBOX_CLEAR_ALL_VECTOR                      0x0000FFFF //mailboxes are defined in 16 LSB of the register

//Macros for WDI functionality
#define WDI_MAILBOX_MASK                                       0x0000000F
#define WDI_MAILBOX_CLEAR_ALL_VECTOR                           0x0000000F
#define WDI_MAILBOX_ENABLE_ALL_VECTOR                          0x0000000F

#define DOORBELL_STATS_ARRAY_SIZE                              3

//Macros for PC functionality
#define POWER_COLLAPSE_MAILBOX_ENABLE_VECTOR    0x00000001 //enable all mailbox 16
#define POWER_COLLAPSE_MAILBOX_CLEAR_VECTOR     0x00000001 //Clear all mailbox 16 interrupt

//Macros for CLK Gate/Ungate Functionality
#define CLK_GATE_MAILBOX_ENABLE_VECTOR    0x00000005 //enable mailbox 16 and 18
#define CLK_GATE_MAILBOX_CLEAR_VECTOR     0x00000005 //Clear mailbox 16 and 18

/**
 * @brief   global database for module. 
*/
static struct 
{
   uint32_t nextMailboxToServe[MBOX_MAX_GROUPS];
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t Mbox0DoorbellTime[DOORBELL_STATS_ARRAY_SIZE];   
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
}gDoorbellDb = {0};


//ISR for mailboxes 0-15 which stands for doorbell of channel  gFirstChannelId to (gFirstChannelId+7)
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#ifdef UC_FEATURE_MHI
void mbox0Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 0);
   uint32_t mailboxToServe;
   notif_t newNotif = {MHI_CHANNEL,MHI_DOORBELL,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,0);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   //verify there are doorbells to serve. Combine the common parts of both doorbell handlers

   if(sttsRegVal)
   {
	  mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, gDoorbellDb.nextMailboxToServe[MBOX_GROUP_0]);

      //send notification to user
      newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mailbox number in the notification

      if (mailboxToServe == IPA_HWP_ASYNC_DMA_REQ_MBOX_n)
      {
         newNotif.context = IMPLICIT_CTXT;
         newNotif.type = ASYNC_MEMCPY_DOORBELL;
         gIpaStats.commonStats.NumDMAReqDoorbells++;
      }
      else
      {
         newNotif.payload = DOORBELL_IRQ_FIRED;
      
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
         gDoorbellDb.Mbox0DoorbellTime[mailboxToServe >> 1] = HWIO_IN(IPA_TAG_TIMER);
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
      }

      NOTIF_Push(newNotif, FALSE);

      gDoorbellDb.nextMailboxToServe[MBOX_GROUP_0] = mailboxToServe + 2; //no need to take care for wrap around - next interrupt will lead to case B

      //Disable Int for this mailbox. It'll be enabled by ChannelSM when needed
      DOORBELL_DisableInt(MHI_CHANNEL_MBOX_GROUP, (uint32_t)newNotif.id);

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 0, 1 << mailboxToServe);
   }
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}

#endif //#ifdef UC_FEATURE_MHI

#if defined UC_FEATURE_POWER_COLLAPSE || defined UC_FEATURE_ZIP || defined UC_FEATURE_REG_WRITE_WA || defined UC_FEATURE_RPM_CLK_GATE

//ISR for mailbox IPA_UC_MAILBOX_m_n, m=0, n=16. This will be used to trigger "Prepare for PC"
//ISR for mailbox IPA_UC_MAILBOX_m_n, m=0, n=19/20/21. This will be used by ZIP module
//ISR for mailbox IPA_UC_MAILBOX_m_n, m=0, n=23. This will be used for CPU Comm
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void mbox1Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 1);
   uint32_t mailboxToServe, mboxIdxToServe;

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,1);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   if (sttsRegVal)
   {
     mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, gDoorbellDb.nextMailboxToServe[MBOX_GROUP_1]);
     mboxIdxToServe = (1 << mailboxToServe);

#ifdef UC_FEATURE_POWER_COLLAPSE
   //Check if Mailbox 16 has been written to
     if(mboxIdxToServe & 0x00000001)
   {
        notif_t newNotif = {IMPLICIT_CTXT,POWER_COLLAPSE,
                       (uint8_t)IPA_PC_NOTIF_SAVE_CONTEXT,0};
#ifdef UC_FEATURE_PC_PROFILING
      // load timer for PC Save Context
      HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
#endif /* UC_FEATURE_PC_PROFILING */      
      //send notification to Power Collapse module
      NOTIF_Push(newNotif, FALSE);
     }
#endif /* UC_FEATURE_POWER_COLLAPSE */

#ifdef UC_FEATURE_RPM_CLK_GATE
     //Check if Mailbox 16 has been written to
     if(mboxIdxToServe & 0x00000001)
     {
        notif_t newNotif = {IMPLICIT_CTXT, RPM_CLK_REQ,
                       (uint8_t)RPM_CLK_GATE_REQ,0};
        //send notification
        NOTIF_Push(newNotif, FALSE);
     }
     else if (mboxIdxToServe & 0x00000004)
     {
        notif_t newNotif = {IMPLICIT_CTXT, RPM_CLK_REQ,
                       (uint8_t)RPM_CLK_UNGATE_REQ,0};
        //send notification
        NOTIF_Push(newNotif, FALSE);
     }
#endif /* UC_FEATURE_RPM_CLK_GATE */


#ifdef UC_FEATURE_ZIP
     if (mboxIdxToServe & ZIP_MAILBOX_MASK) //Check if Mailbox 19/20/21 has been written to
     {
        notif_t newNotif = {IMPLICIT_CTXT,ZIP_DOORBELL, (uint8_t)mailboxToServe,0};
        //send notification to Zip module
        NOTIF_Push(newNotif, FALSE);

        //If either Mbox 20 or 21 had fired, disable and clear Int for both the mboxes. 
        //It'll be enabled by ZIP SM when needed
        if (mboxIdxToServe & ZIP_MAILBOX_Q_MASK)
        {

#ifdef UC_QDSS_ZIP_PROFILING
           HWIO_OUT(IPA_UC_EVENTS, QDSS_DOORBELL_IRQ);
#endif /* UC_QDSS_ZIP_PROFILING */ 

           uint32_t val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, 1);
           HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 1, (val & ~(ZIP_MAILBOX_Q_MASK)));

           //We clear once again at the end of this function. Revisit
           HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 1, ZIP_MAILBOX_Q_MASK); 
   }
   }
#endif /* UC_FEATURE_ZIP */
     
#ifdef UC_FEATURE_REG_WRITE_WA
     if (mboxIdxToServe & CPU_COMM_MAILBOX_MASK) //Check if CPU has triggered the DB for a command
     {
        notif_t newNotif = {IMPLICIT_CTXT,CPU_COMM, 0,0};
        //send notification to Cpu Comm module
        NOTIF_Push(newNotif, FALSE);
        
     }
#endif /* UC_FEATURE_REG_WRITE_WA */

#ifdef GSI_MSI_WA
     if (mboxIdxToServe & GSI_MAILBOX_MASK) //Check if GSI has triggered the DB
     {
        notif_t newNotif = {IMPLICIT_CTXT, GSI_MSI_NOTIF, 0, 0};
        //send notification to GSI Mgr
        NOTIF_Push(newNotif, FALSE);       
     }
#endif /* GSI_MSI_WA */
     
     gDoorbellDb.nextMailboxToServe[MBOX_GROUP_1] = mailboxToServe + 1;

     //clear doorbell bit 
     HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 1, mboxIdxToServe);
   }

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}
#endif /* UC_FEATURE_POWER_COLLAPSE */

//ISR for mailboxes 48 - 63 which are used for WDI Tx and Rx path
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
#ifdef UC_FEATURE_WDI
void mbox3Int_Handler(void) __irq
{
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 3);
   uint32_t mailboxToServe;
   static notif_t newNotif = {IMPLICIT_CTXT,WDI_DOORBELL,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,3);

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_StartCountdownTimer();
#endif /* UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED */

   //verify there are doorbells to serve

   if(sttsRegVal)
   {
      mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, gDoorbellDb.nextMailboxToServe[MBOX_GROUP_3]);

      //send notification to user - in the notification indicate the mailbox number
      newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mail box number on which interrupt happened
      NOTIF_Push(newNotif, FALSE);

      gDoorbellDb.nextMailboxToServe[MBOX_GROUP_3] = mailboxToServe + 1; //no need to take care for wrap around - next interrupt will lead to case B

      //Disable Int for this mailbox. It'll be enabled by WDI Tx / Rx SM when needed
      DOORBELL_DisableInt(IPA_HW_WDI_MBOX_GROUP, (uint32_t)newNotif.id);

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 3, 1 << mailboxToServe);
   }
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
}

#endif //#ifdef UC_FEATURE_WDI
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void DOORBELL_Init(void)
{
   uint32_t clearVector = 0;
   uint32_t enableVector = 0;

#ifdef UC_FEATURE_MHI
   //Disable Mailbox interrupts for MHI
   NVIC_DisableIrq(NVIC_DRV_MBOX_0_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 0, 0);

   //clear interrupts
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 0, DOORBELL_MAILBOX_CLEAR_ALL_VECTOR);
   
   //enable interrupts
   NVIC_EnableIrq(NVIC_DRV_MBOX_0_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 0, DOORBELL_MAILBOX_ENABLE_VECTOR);
#endif //UC_FEATURE_MHI


#ifdef UC_FEATURE_POWER_COLLAPSE 
  clearVector  |= POWER_COLLAPSE_MAILBOX_CLEAR_VECTOR;
  enableVector |= POWER_COLLAPSE_MAILBOX_ENABLE_VECTOR;
#endif //UC_FEATURE_POWER_COLLAPSE

#ifdef UC_FEATURE_RPM_CLK_GATE
  clearVector  |= CLK_GATE_MAILBOX_CLEAR_VECTOR;
  enableVector |= CLK_GATE_MAILBOX_ENABLE_VECTOR;
#endif //UC_FEATURE_RPM_CLK_GATE

#ifdef UC_FEATURE_ZIP 
  clearVector  |= ZIP_MAILBOX_MASK;
  enableVector |= ZIP_MAILBOX_MASK;
#endif //UC_FEATURE_ZIP

#ifdef UC_FEATURE_REG_WRITE_WA 
  clearVector  |= CPU_COMM_MAILBOX_MASK;
  enableVector |= CPU_COMM_MAILBOX_MASK;
#endif //UC_FEATURE_REG_WRITE_WA


#ifdef GSI_MSI_WA
  clearVector  |= GSI_MAILBOX_MASK;
  enableVector |= GSI_MAILBOX_MASK;
#endif /* GSI_MSI_WA */

#if defined UC_FEATURE_POWER_COLLAPSE || defined UC_FEATURE_ZIP || defined UC_FEATURE_REG_WRITE_WA || defined UC_FEATURE_RPM_CLK_GATE || defined GSI_MSI_WA
   //Disable Mailbox interrupts for MHI
   NVIC_DisableIrq(NVIC_DRV_MBOX_1_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 1, 0);

   //clear interrupts
   NVIC_ClearIrq(NVIC_DRV_MBOX_1_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 1, clearVector);
   
   //enable interrupts
   NVIC_EnableIrq(NVIC_DRV_MBOX_1_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 1, enableVector);
#endif //UC_FEATURE_POWER_COLLAPSE || UC_FEATURE_ZIP || UC_FEATURE_REG_WRITE_WA || defined UC_FEATURE_RPM_CLK_GATE || GSI_MSI_WA


#ifdef UC_FEATURE_WDI
   //Disable Mailboxes for MHI - Mailbox Group 3
   NVIC_DisableIrq(NVIC_DRV_MBOX_3_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 3, 0);

   //clear interrupts
   NVIC_ClearIrq(NVIC_DRV_MBOX_3_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 
			 3,
			 WDI_MAILBOX_CLEAR_ALL_VECTOR);
   
   //enable interrupts
   NVIC_EnableIrq(NVIC_DRV_MBOX_3_IRQ);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, 
			 3, 
			 WDI_MAILBOX_ENABLE_ALL_VECTOR);

#endif //UC_FEATURE_WDI
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t DOORBELL_GetValue(uint8_t mboxGroup, uint8_t hChannel)
{
   //read values from uc DRAM

   uint32_t* mbox_addr; //return only the 32 LSB of the doorbell since upper 32 bits assume to be the same

   mbox_addr = (uint32_t*)(DOORBELL_BASE_ADDRESS + DOORBELL_MBOX_REG_NUM_TO_MBOX_ADDR_OFFSET(mboxGroup, hChannel));

   return (*mbox_addr);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void DOORBELL_SetValue(uint8_t mboxGroup, uint8_t hChannel, uint32_t value)
{
   //set values to uc DRAM
   uint32_t* mbox_addr;

   mbox_addr = (uint32_t*)(DOORBELL_BASE_ADDRESS + DOORBELL_MBOX_REG_NUM_TO_MBOX_ADDR_OFFSET(mboxGroup, hChannel));

   (*mbox_addr) = value;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void DOORBELL_EnableInt(uint8_t mboxGroup, uint32_t mailboxToEnable, uint8_t clrDb)
{
   uint32_t val;

   if (TRUE == clrDb)
   {
     //clear doorbell bit 
     HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, mboxGroup, 1 << mailboxToEnable);
   }

   //Enable Interrupt
   val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, mboxGroup);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, mboxGroup, (val | (1 << mailboxToEnable)));
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
void DOORBELL_DisableInt(uint8_t mboxGroup, uint32_t mailboxToDisable)
{
   uint32_t val;

   val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, mboxGroup);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, mboxGroup, (val & ~(1 << mailboxToDisable)));

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void DOORBELL_EnableIntMask(uint8_t mboxGroup, uint32_t mailboxMask)
{
   uint32_t val;

   //clear doorbell bit 
   HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, mboxGroup, mailboxMask);

   //Enable Interrupt
   val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, mboxGroup);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, mboxGroup, (val | mailboxMask));
} /* DOORBELL_EnableIntMask */

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void DOORBELL_DisableIntMask(uint8_t mboxGroup, uint32_t mailboxMask)
{
   uint32_t val;

   val = HWIO_INI(IPA_UC_MBOX_INT_EN_n, mboxGroup);
   HWIO_OUTI(IPA_UC_MBOX_INT_EN_n, mboxGroup, (val & ~(mailboxMask)));
}
