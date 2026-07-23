/*=========================================================================*//**
    @file  services.cpp

    @brief Implements general services 
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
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

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
void SERVICES_InitAddressConversion(const ServicesAddressInfo_t* ranges)
{
    gServicesDb.range[SERVICES_ADDRESS_TYPE_DATA] = ranges[SERVICES_ADDRESS_TYPE_DATA];
    gServicesDb.range[SERVICES_ADDRESS_TYPE_DESCRIPTOR] = ranges[SERVICES_ADDRESS_TYPE_DESCRIPTOR];
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM
ServicesAddressInfo_t* SERVICES_GetDB(SERVICES_ADDRESS_TYPE type)
{
  return &gServicesDb.range[type];
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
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

//Only __clz intrinsic available in ARM. Hence implementing ctz based on clz
inline static uint32_t SERVICES_CntTrailingZero(uint32_t request)
{
   uint32_t leadingZeroCnt = __clz(request & -request);
   return request ? (31 - leadingZeroCnt) : leadingZeroCnt;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t SERVICES_RoundRobinArbiter(uint32_t request, uint32_t highestPrioBit)
{
   // Round Robin treatment:
   // |++|++|++|++|++|++|++|++|
   //      ^     ^         ^
   //      A     X         B
   // X is the last served bit. There are 2 cases:
   // A current bit is to the left of last served bit
   // B current bit is to the right of last served bit

	//alternate implementation


//   uint32_t shiftedRequest = request >> highestPrioBit;
//
//   if(shiftedRequest)
//   {
//      //case A
//      return highestPrioBit + SERVICES_CntTrailingZero(shiftedRequest);
//   }
//   else
//   {
//      //case B
//      return SERVICES_CntTrailingZero(request);
//   }

	uint32_t shiftedRequest = ROR(request, highestPrioBit);
 
        return ( (SERVICES_CntTrailingZero(shiftedRequest) + highestPrioBit) % 32);
}
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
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

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
PRAGMA_PLACE_CODE_IN_DRAM 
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

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void uCBusySpin(uint32_t numNOPs)
{
   uint32_t i; 
   for(i=0; i<numNOPs; i++) 
   {
      __nop();
   }
}
