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
#include "nvic_drv.h"
#include "notif_mgr.h"
#include "ipa_hw_interface_i.h"
#include "services.h"

#ifdef FEATURE_UT
#include "ipa_hwp_unit_test.h"
#endif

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
#define DOORBELL_BASE_ADDRESS								    0x9F00

#define DOORBELL_STATS_ARRAY_SIZE                              3

/**
 * @brief   global database for module. 
*/
struct 
{
   uint32_t nextMailboxToServe[MBOX_MAX_GROUPS];
#ifdef UC_FEATURE_COLLECT_TIMESTAMPS
   uint32_t Mbox0DoorbellTime[DOORBELL_STATS_ARRAY_SIZE];   
#endif /* UC_FEATURE_COLLECT_TIMESTAMPS */
}gDoorbellDb = {{0}};

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void DOORBELL_Init(void)
{
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void ucMailboxInt_Handler(void) __irq
{

  return;

}

//ISR for mailboxes 0-15 which stands for doorbell of channel  gFirstChannelId to (gFirstChannelId+7)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void ucMailbox_0_Int_Handler(void) __irq
{
#ifdef FEATURE_UT
   ut_mbox0Int_Handler();
#else
   uint32_t sttsRegVal = HWIO_INI(IPA_UC_MBOX_INT_STTS_n, 0);
   uint32_t mailboxToServe;
   notif_t newNotif = {IMPLICIT_CLNT,MBOX_0_DB,0,0};

   //Mask the interrupts that are not enabled
   sttsRegVal &= HWIO_INI(IPA_UC_MBOX_INT_EN_n,0);

   //verify there are doorbells to serve. Combine the common parts of both doorbell handlers

   if(sttsRegVal)
   {
	  mailboxToServe = SERVICES_RoundRobinArbiter(sttsRegVal, gDoorbellDb.nextMailboxToServe[MBOX_GROUP_0]);

      //send notification to user
      newNotif.id = (uint8_t)((mailboxToServe)); //Pass the mailbox number in the notification

      NOTIF_Push(&newNotif, FALSE);

      gDoorbellDb.nextMailboxToServe[MBOX_GROUP_0] = mailboxToServe + 1; //no need to take care for wrap around - next interrupt will lead to case B

      DOORBELL_DisableInt(MBOX_GROUP_0, (uint32_t)newNotif.id);

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 0, 1 << mailboxToServe);

      DOORBELL_EnableInt(MBOX_GROUP_0, (uint32_t)newNotif.id,FALSE);

   }
#endif 

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//ISR for mailbox IPA_UC_MAILBOX_m_n, m=0, n=16. This will be used to trigger "Prepare for PC" 
uint32_t ucMailbox_1_Int_Handler_entered=0;
void ucMailbox_1_Int_Handler(void) __irq
{
  ucMailbox_1_Int_Handler_entered++;
#ifdef FEATURE_UT
    ut_mbox1Int_Handler();
#else
  
#ifdef UC_FEATURE_PC_VERIF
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

      //Check if Mailbox 16 has been written to
      if(mboxIdxToServe & 0x00000001)
      {
        notif_t newNotif = {IMPLICIT_CLNT,POWER_COLLAPSE,
                       (uint8_t)IPA_PC_NOTIF_SAVE_CONTEXT,0};
#ifdef UC_FEATURE_PC_PROFILING
        // load timer for PC Save Context
        HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
#endif /* UC_FEATURE_PC_PROFILING */      
        //send notification to Power Collapse module
        NOTIF_Push(&newNotif, FALSE);
      }
      gDoorbellDb.nextMailboxToServe[MBOX_GROUP_1] = mailboxToServe + 1;

      //clear doorbell bit 
      HWIO_OUTI(IPA_UC_MBOX_INT_CLR_n, 1, mboxIdxToServe);
    }
  
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
   SERVICES_CalcCpuUsage();
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
#endif //UC_FEATURE_PC_VERIF
#endif
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void ucMailbox_2_Int_Handler(void) __irq
{
#ifdef FEATURE_UT
   ut_mbox2Int_Handler();
#else
 
 
#endif
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void ucMailbox_3_Int_Handler(void) __irq
{
#ifdef FEATURE_UT
   ut_mbox3Int_Handler();
#endif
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

