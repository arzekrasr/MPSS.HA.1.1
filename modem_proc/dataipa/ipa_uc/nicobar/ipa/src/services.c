/*!
  @file
  services.c

  @brief
  Implements general services 

*/
/*===========================================================================

  Copyright (c) 2017 QUALCOMM Technologies Incorporated. All Rights Reserved

  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  QUALCOMM Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of QUALCOMM Technologies Incorporated.

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/src/services.c#1 $
==============================================================================*/

#include "services.h"
#include "msmhwio.h"
#include "msmhwioreg.h"

//global database for module
static struct 
{
	ServicesAddressInfo_t range[SERVICES_ADDRESS_TYPE_COUNT];
} gServicesDb;

// user flags related to IPA_CPU_2_HW_CMD_UPDATE_FLAGS command
uint32_t gUserFlags;

#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
uint64_t irq_cpu_usage_time = 0;
#endif

/******************************************************************************
******************************************************************************/
void SERVICES_InitAddressConversion(const ServicesAddressInfo_t* ranges)
{
    gServicesDb.range[SERVICES_ADDRESS_TYPE_DATA] = ranges[SERVICES_ADDRESS_TYPE_DATA];
    gServicesDb.range[SERVICES_ADDRESS_TYPE_DESCRIPTOR] = ranges[SERVICES_ADDRESS_TYPE_DESCRIPTOR];
}

/******************************************************************************
******************************************************************************/
ServicesAddressInfo_t* SERVICES_GetDB(SERVICES_ADDRESS_TYPE type)
{
  return &gServicesDb.range[type];
}


/******************************************************************************
******************************************************************************/
uint32_t SERVICES_ConvertHostToDeivceAddress(uint64_t hostAddress, SERVICES_ADDRESS_TYPE type, uint8_t checkIfAddressValid)
{
   uint64_t offset;
   ServicesAddressInfo_t* range = &gServicesDb.range[type];

   offset = hostAddress - range->pciHostBaseAddress;

   if(checkIfAddressValid)
   {
      if(offset > range->pciRangeInBytes)
      {
         return SERVICES_INVALID_ADDRESS;
      }
   }

   return (uint32_t)(offset + range->pciDeviceBaseAddress);
}

/******************************************************************************
******************************************************************************/
uint64_t SERVICES_ConvertDeviceToHostAddress(uint32_t deviceAddress, SERVICES_ADDRESS_TYPE type, uint8_t checkIfAddressValid)
{
   ServicesAddressInfo_t* range = &gServicesDb.range[type];
   uint32_t offset;

   offset = deviceAddress - range->pciDeviceBaseAddress;

   if(checkIfAddressValid)
   {
      if(offset > range->pciRangeInBytes)
      {
         return SERVICES_INVALID_ADDRESS;
      }
   }

   return (offset + range->pciHostBaseAddress);
}

/******************************************************************************
******************************************************************************/
inline static uint32_t SERVICES_CntTrailingZero(uint32_t request)
{
   uint32_t Rd;
   __asm__ volatile ("ctz %[Rd], %[request]" : [Rd]"=r"(Rd) : [request]"r"(request));
   return Rd;
}

/******************************************************************************
******************************************************************************/
uint32_t SERVICES_RoundRobinArbiter(uint32_t request, uint32_t highestPrioBit)
{
  // Round Robin treatment:
  // |++|++|++|++|++|++|++|++|
  //      ^     ^         ^
  //      A     X         B
  // X is the last served bit. There are 2 cases:
  // A current bit is to the left of last served bit
  // B current bit is to the right of last served bit

  uint32_t shiftedRequest = request >> highestPrioBit;
  if(shiftedRequest)
  {
    //case A
    return highestPrioBit + SERVICES_CntTrailingZero(shiftedRequest);
  }
  else
  {
    //case B
    return SERVICES_CntTrailingZero(request);
  }
}

/******************************************************************************
******************************************************************************/
#ifndef UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED
/*
  This function call is to be made only from interrupt handler functions
*/
void SERVICES_StartCountdownTimer()
{
   uint32_t uc_timer2_count;
   //Check if this call is from an interrupt that fired while we were sleeping
   //We can do this by checking whether the uC timer 2 is active. If yes, then
   //we know that this interrupt fired while processing a notification
   uc_timer2_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,2);
   
   if(uc_timer2_count == 0x0)
   {
      //Start the uC_timer_3 with a value of 0.4 ms (assuming 150MHz clock)
      HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_START_VAL);
   }
}

/*
  This function call is to be made only from interrupt handler functions
*/
void SERVICES_CalcCpuUsage()
{
   uint16_t uc_timer3_rem_count;
   //Read the current status from the count down timer. 
   //Assumption is that we would not have spent 0.4 ms in the function that we are profiling
   uc_timer3_rem_count = HWIO_INI(IPA_UC_TIMER_STATUS_n,3);

   if(uc_timer3_rem_count != 0)
   {
      //Timer active - Stop the countdown timer
      HWIO_OUTI(IPA_UC_TIMER_CTRL_n,3,IPA_UC_CPU_PROFILING_TIMER_RESET_VAL);

      //CPU usage time is in clock ticks
      irq_cpu_usage_time += 
         (IPA_UC_CPU_PROFILING_TIMER_START_VAL - uc_timer3_rem_count);
   }

}
#endif //UC_FEATURE_CPU_PROFILING_IRQ_HDLR_DISABLED

/******************************************************************************
******************************************************************************/

void MemClear(uint32_t addr, uint32_t numBytes)
{
   uint8_t *ptr;
   uint32_t loopCnt;

   NVIC_DisableInterrupts();

   ptr = (uint8_t*)addr;
   for (loopCnt=0; loopCnt<numBytes; loopCnt++) 
   {
      ptr[loopCnt]=(uint8_t)0;
   }

   NVIC_EnableInterrupts();
}

/******************************************************************************
******************************************************************************/
void uCBusySpin(uint32_t numNOPs)
{
   uint32_t i; 
   for(i=0; i<numNOPs; i++) 
   {
       __asm__ volatile ("nop");
   }
}

void MemWcopy(uint32_t *src, uint32_t *dest,uint8_t size)
{  
  uint8_t i=0;
  size = size/(sizeof(uint32_t));
  
  for(i=0; i<size ; i++)
  {
    dest[i]= src[i];
  }
}


uint8_t MemCmp(uint32_t src, uint32_t dest,uint8_t size)
{  
  uint8_t i=0;
  uint8_t *src_ptr = (uint8_t*)src;

  uint8_t *dst_ptr =(uint8_t*)dest ;

  for(i=0; i<size ; i++)
  {
    if(src_ptr[i] != dst_ptr[i])
    { 
      return 0;
    } 
  }
  return 1;
}


