/*!
  @file
  ring.h

  @brief
  Implements the ring APIs for management of rings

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

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/sdx24/ipa/src/ring.c#1 $
==============================================================================*/
#include "ring.h"
#include "services.h"
#include "ipa_hw_interface.h"

#define RING_ADDRESS_BOUNDARY_LIMIT_IN_BYTES           1024 //QMB read/write can not cross address of 1K
#define RING_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK          (RING_ADDRESS_BOUNDARY_LIMIT_IN_BYTES-1)
#define RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(re_size) (RING_ADDRESS_BOUNDARY_LIMIT_IN_BYTES >> re_size)         //1KB address boundary
#define RING_ADDRESS_BOUNDARY_LIMIT_ELEMENT_MASK(re_size)(RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(re_size)-1)

/******************************************************************************
******************************************************************************/
uint8_t ring_init(ring_struct *ring,
	         uint64_t hostBaseAddress, 
             uint64_t sizeInBytes, 
             int8_t   ringElementSize_a, 
             uint64_t hostWp, 
             boolean  convertToDeviceSpace)
{
   uint32_t sizeInElements;
   uint32_t wpIndex;
   //Store the size of the ring element as this can change with each protocol
   ring->ringElementSize = ringElementSize_a;

   if(convertToDeviceSpace)
   {
     ring->baseAddress = SERVICES_ConvertHostToDeivceAddress(hostBaseAddress, SERVICES_ADDRESS_TYPE_DESCRIPTOR, TRUE);
   }
   else
   {
     ring->baseAddress = hostBaseAddress;
   }
    wpIndex = (uint32_t)((hostWp - hostBaseAddress) >> ring->ringElementSize);
   
   if(SERVICES_INVALID_ADDRESS == ring->baseAddress)
   {
      return FALSE;
   }

   //convert size from bytes to index
   sizeInElements = (uint32_t)(sizeInBytes >> ring->ringElementSize);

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

   ring->size = (uint16_t)sizeInElements;

   //check read and write pointer are within valid range
   if(wpIndex >= ring->size)
   {
	   return FALSE;
   }

   //verify the address of ring is align to element size as defined in MHI spec
   if(ring->baseAddress & ((1<<ring->ringElementSize)-1))
   {
	   //return FALSE; //todo temp
   }

   ring->baseDistanceFromBoundaryInIndex = ((ring->baseAddress & RING_ADDRESS_BOUNDARY_LIMIT_BYTE_MASK) >> ring->ringElementSize);
   ring->hostBaseAddressLsb = (uint32_t)hostBaseAddress;
   ring->ri = (uint16_t)0;
   ring->wi = (uint16_t)wpIndex;
   ring->pi = (uint16_t)0;

   return TRUE;
}

/******************************************************************************
******************************************************************************/
int32_t ring_setWiLsb(ring_struct *ring,uint32_t hostWpLsb)
{
   int32_t index = (hostWpLsb - ring->hostBaseAddressLsb) >> ring->ringElementSize;

   if((index >= ring->size) || (index < 0))
   {
      return -1;
   }

   ring->wi = (uint16_t)index;

   return index;
}

/******************************************************************************
******************************************************************************/
int32_t  ring_setWi(ring_struct *ring,uint32_t index)
{
   if(index >= ring->size)
   {
      return -1;
   }

   ring->wi = (uint16_t)index;

   return index;
}

/******************************************************************************
******************************************************************************/
int32_t  ring_setRi(ring_struct *ring,uint32_t index)
{
   if(index >= ring->size)
   {
      return -1;
   }

   ring->ri = (uint16_t)index;

   return index;
}

/******************************************************************************
******************************************************************************/
int32_t  ring_setPi(ring_struct *ring,uint32_t index)
{
   if((index >= ring->size))
   {
      return -1;
   }

   ring->pi = (uint16_t)index;

   return index;
}

/******************************************************************************
******************************************************************************/
uint16_t ring_advanceRi(ring_struct *ring,uint32_t elemCount)
{
   //we assume here user knows what he does and elemCount >= to the number of pending elements getNumPendElem()
   ring->ri = (ring->ri + elemCount) % ring->size;

   return ring->ri;
}

/******************************************************************************
******************************************************************************/
uint16_t ring_advanceWi(ring_struct *ring,uint32_t elemCount)
{
  //we assume here user knows what he does and elemCount >= to the number of pending elements getNumPendElem()
   ring->wi = (ring->wi + elemCount) % ring->size;

   return ring->wi;
}

/******************************************************************************
******************************************************************************/
uint16_t ring_advancePi(ring_struct *ring,uint32_t elemCount)
{
  //we assume here user knows what he does and elemCount >= to the number of pending elements getNumPendElem()
   ring->pi = (ring->pi + elemCount) % ring->size;

   return ring->pi;
}

/******************************************************************************
******************************************************************************/
uint64_t ring_convertIndexToPointer(ring_struct *ring,uint16_t elementIndex) 
{
  return SERVICES_ConvertDeviceToHostAddress((ring->baseAddress + (elementIndex << ring->ringElementSize)), SERVICES_ADDRESS_TYPE_DESCRIPTOR, FALSE);
}

/******************************************************************************
******************************************************************************/
uint32_t ring_getNumConsecutivePendElem(ring_struct *ring) 
{
   uint32_t res;
   uint32_t distanceFromAddrLimit;

   //Calculate distance in indices from 1K boundary
   distanceFromAddrLimit = (RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(ring->ringElementSize)) - 
                           ((ring->baseDistanceFromBoundaryInIndex + ring->ri) & RING_ADDRESS_BOUNDARY_LIMIT_ELEMENT_MASK(ring->ringElementSize));

   //calculate the amount of pending elements till the end of the ring
   if(ring->wi >= ring->ri)
   {
      res = ring->wi - ring->ri;
   }
   else
   {
	  //wp wrapped around case
      res =  ring->size - ring->ri;
   }

   //take the minimum number between res, baseDistanceFromBoundaryInIndex and RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS
   res = MIN(res, RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS((ring->baseAddress+(ring->ri << ring->ringElementSize)), 
                                                       ring->ringElementSize));
   res = MIN(res, distanceFromAddrLimit);

   return res;
}

/******************************************************************************
******************************************************************************/
uint32_t ring_getNumConsecutiveWritableElem(ring_struct *ring) 
{
   uint32_t res = 0;
   uint32_t distanceFromAddrLimit;

   //Calculate distance in indices from 1K boundary
   distanceFromAddrLimit = (RING_ADDRESS_BOUNDARY_LIMIT_IN_ELEMENTS(ring->ringElementSize)) - 
                           ((ring->baseDistanceFromBoundaryInIndex + ring->wi) & RING_ADDRESS_BOUNDARY_LIMIT_ELEMENT_MASK(ring->ringElementSize));

   //calculate the amount of pending elements till the end of the ring
   
   if(ring->wi >= ring->ri)
   {
     //Set the value of res as the size of the ring
     res = ring->size - ring->wi;
     //If the read pointer is at 0, subtract 1 from res. This is to prevent filling up the ring
     //thereby making wp = rp
     if(ring->ri == 0)
     {
       res-- ;
     }
   }
   else if(ring->wi < ring->ri)
   {
	  //wp wrapped around case
      res = ring->ri - ring->wi - 1;
   }
 
   //take the minimum number between res, baseDistanceFromBoundaryInIndex and RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS
   res = MIN(res, RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS((ring->baseAddress+(ring->wi << ring->ringElementSize)),
                                                       ring->ringElementSize));
   res = MIN(res, distanceFromAddrLimit);

   return res;
}

#ifdef UC_ENABLE_DEBUG_LOGGING
/******************************************************************************
******************************************************************************/
void ring_logRingState
(
  ring_struct *ring,
  uint32_t         actualReadPointer,
  IpaHwRingStats_t *pRingStats
)
{
   uint16_t currentUsage;
   uint16_t actual_rp = (uint16_t)actualReadPointer;

   currentUsage = (ring->wi >= actual_rp)? (ring->wi-actual_rp):(ring->size - actual_rp + ring->wi);

   pRingStats->RingUtilCount++;

   if (0 == currentUsage)
   {
      pRingStats->ringEmpty++;
   }
   else if (ring->size == (currentUsage + 1) )
   {
      pRingStats->ringFull++;
   }
   else if (currentUsage > (( ring->size * 3) / 4))
   {
      pRingStats->ringUsageHigh++;
   }
   else if (currentUsage < (ring->size / 4))
   {
      pRingStats->ringUsageLow++;
   }
}
#endif //UC_ENABLE_DEBUG_LOGGING
