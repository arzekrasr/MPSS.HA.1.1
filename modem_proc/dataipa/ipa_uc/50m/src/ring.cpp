/*=========================================================================*//**
    @file  ring.cpp

    @brief Implements the ring class for management of transfer/event ring
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "ring.h"
#include "services.h"

#define RING_ADDRESS_BOUNDARY_LIMIT_IN_BYTES           1024 //QMB read/write can not cross address of 1K
#define RING_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK          (RING_ADDRESS_BOUNDARY_LIMIT_IN_BYTES-1)
#define RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(re_size) (RING_ADDRESS_BOUNDARY_LIMIT_IN_BYTES >> re_size)         //1KB address boundary
#define RING_ADDRESS_BOUNDARY_LIMIT_ELEMENT_MASK(re_size)(RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(re_size)-1)

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//PRAGMA_PLACE_CODE_IN_DRAM
uint8_t ring::init(__packed uint64_t& hostBaseAddress, 
                   __packed uint64_t& sizeInBytes, 
                   uint8_t            ringElementSize_a, 
                   __packed uint64_t  &hostWp, 
                   boolean            convertToDeviceSpace)
{
   uint32_t sizeInElements;

   //Store the size of the ring element as this can change with each protocol
   ringElementSize = ringElementSize_a;

   if(convertToDeviceSpace)
   {
   baseAddress = SERVICES_ConvertHostToDeivceAddress(hostBaseAddress, SERVICES_ADDRESS_TYPE_DESCRIPTOR, TRUE);
   }
   else
   {
     baseAddress = hostBaseAddress;
   }
   int32_t wpIndex = (uint32_t)((hostWp - hostBaseAddress) >> ringElementSize);
   
   if(SERVICES_INVALID_ADDRESS == baseAddress)
   {
      return FALSE;
   }

   //convert size from bytes to index
   sizeInElements = (uint32_t)(sizeInBytes >> ringElementSize);

   //verify the size of ring does not exceed limits
   if(sizeInElements > UC_UINT16_MAX)
   {
      return FALSE;
   }

   //32 MSBs of all elements in ring must be the same
   if((uint32_t)(hostBaseAddress >> 32) != (uint32_t)((hostBaseAddress + sizeInBytes) >> 32))
   {
	   return FALSE;
   }

   size = (uint16_t)sizeInElements;

   //check read and write pointer are within valid range
   if((wpIndex >= size) || (wpIndex < 0))
   {
	   return FALSE;
   }

   //verify the address of ring is align to element size as defined in MHI spec
   if(baseAddress & ((1<<ringElementSize)-1))
   {
	   //return FALSE; //todo temp
   }

   baseDistanceFromBoundaryInIndex = ((baseAddress & RING_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK) >> ringElementSize);
   hostBaseAddressLsb = (uint32_t)hostBaseAddress;
   ri = (uint16_t)0;
   wi = (uint16_t)wpIndex;
   pi = (uint16_t)0;

   return TRUE;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int32_t ring::setWiLsb(uint32_t hostWpLsb)
{
   int32_t index = (hostWpLsb - hostBaseAddressLsb) >> ringElementSize;

   if((index >= size) || (index < 0))
   {
      return -1;
   }

   wi = (uint16_t)index;

   return index;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int32_t  ring::setWi(uint32_t index)
{
   if(index >= size)
   {
      return -1;
   }

   wi = (uint16_t)index;

   return index;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int32_t  ring::setRi(uint32_t index)
{
   if(index >= size)
   {
      return -1;
   }

   ri = (uint16_t)index;

   return index;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
int32_t  ring::setPi(uint32_t index)
{
   if((index >= size))
   {
      return -1;
   }

   pi = (uint16_t)index;

   return index;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint16_t ring::advanceRi(uint32_t elemCount)
{
   //we assume here user knows what he does and elemCount >= to the number of pending elements getNumPendElem()
   ri = (ri + elemCount) % size;

   return ri;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint16_t ring::advanceWi(uint32_t elemCount)
{
  //we assume here user knows what he does and elemCount >= to the number of pending elements getNumPendElem()
   wi = (wi + elemCount) % size;

   return wi;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint16_t ring::advancePi(uint32_t elemCount)
{
  //we assume here user knows what he does and elemCount >= to the number of pending elements getNumPendElem()
   pi = (pi + elemCount) % size;

   return pi;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint64_t ring::convertIndexToPointer(uint16_t elementIndex) const
{
  return SERVICES_ConvertDeviceToHostAddress((baseAddress + (elementIndex << ringElementSize)), SERVICES_ADDRESS_TYPE_DESCRIPTOR, FALSE);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t ring::getNumConsecutivePendElem(void) const
{
   uint32_t res;
   uint32_t distanceFromAddrLimit;

   //Calculate distance in indices from 1K boundary
   distanceFromAddrLimit = (RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(ringElementSize)) - 
                           ((baseDistanceFromBoundaryInIndex + ri) & RING_ADDRESS_BOUNDARY_LIMIT_ELEMENT_MASK(ringElementSize));

   //calculate the amount of pending elements till the end of the ring
   if(wi >= ri)
   {
      res = wi - ri;
   }
   else
   {
	  //wp wrapped around case
      res =  size - ri;
   }

   //take the minimum number between res, baseDistanceFromBoundaryInIndex and RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS
   res = MIN(res, RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS((baseAddress+(ri << ringElementSize)), 
                                                       ringElementSize));
   res = MIN(res, distanceFromAddrLimit);

   return res;
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
uint32_t ring::getNumConsecutiveWritableElem(void) const
{
   uint32_t res;
   uint32_t distanceFromAddrLimit;

   //Calculate distance in indices from 1K boundary
   distanceFromAddrLimit = (RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(ringElementSize)) - 
                           ((baseDistanceFromBoundaryInIndex + wi) & RING_ADDRESS_BOUNDARY_LIMIT_ELEMENT_MASK(ringElementSize));

   //calculate the amount of pending elements till the end of the ring
   
   if(wi >= ri)
   {
     //Set the value of res as the size of the ring
     res = size - wi;
     //If the read pointer is at 0, subtract 1 from res. This is to prevent filling up the ring
     //thereby making wp = rp
     if(ri == 0)
     {
       res-- ;
     }
   }
   else if(wi < ri)
   {
	  //wp wrapped around case
      res = ri - wi - 1;
   }
 
   //take the minimum number between res, baseDistanceFromBoundaryInIndex and RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS
   res = MIN(res, RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS((baseAddress+(wi << ringElementSize)),
                                                       ringElementSize));
   res = MIN(res, distanceFromAddrLimit);

   return res;
}

#ifdef UC_ENABLE_DEBUG_LOGGING
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
void ring::logRingState
(
  uint32_t         actualReadPointer,
  IpaHwRingStats_t *pRingStats
)
{
   uint16_t currentUsage;
   uint16_t actual_rp = (uint16_t)actualReadPointer;

   currentUsage = (wi >= actual_rp)? (wi-actual_rp):(size - actual_rp + wi);

   pRingStats->RingUtilCount++;

   if (0 == currentUsage)
   {
      pRingStats->ringEmpty++;
   }
   else if (size == (currentUsage + 1) )
   {
      pRingStats->ringFull++;
   }
   else if (currentUsage > (( size * 3) / 4))
   {
      pRingStats->ringUsageHigh++;
   }
   else if (currentUsage < (size / 4))
   {
      pRingStats->ringUsageLow++;
   }
}
#endif //UC_ENABLE_DEBUG_LOGGING
