/*=========================================================================*//**
    @file  ring.h

    @brief Declares the ring class for management of transfer/event ring
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef RING_H_
#define RING_H_

#include "global_defs.h"
#include "services.h"

/**
 * @brief   Defines the alignment needed to bring in max data 
 *          (128 bytes) using QMB. If address is not aligned we
 *          can only bring in 128 - (addr % 8)
 *  
*/
#define IPA_UC_QMB_ALIGNMENT_BOUNDARY 8
#define IPA_UC_QMB_MAX_TRANSFER_SIZE  128

#define RING_MAX_QMB_TRANSFER_SIZE(rw_ptr) ((rw_ptr%IPA_UC_QMB_ALIGNMENT_BOUNDARY) > 0)? \
        IPA_UC_QMB_MAX_TRANSFER_SIZE - (rw_ptr%IPA_UC_QMB_ALIGNMENT_BOUNDARY) : IPA_UC_QMB_MAX_TRANSFER_SIZE

#define RING_MAX_NUMBER_CONSECUTIVE_ELEMENTS(rw_ptr, re_size)    ((RING_MAX_QMB_TRANSFER_SIZE(rw_ptr)) >> re_size)

//The Ring class object declared in channel and event sm are packed. 
//Hence the class needs to be packed as well
//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

class ring
{
public:

   /**
    * @brief   Initialize ring class.
    *
    * @note    _packed is used in this function definition because 
    *          MhiChannelContextArray is a packed struct.
    *
    * @param   hostBaseAddress   The ring base address in host address space.
    * @param   sizeInBytes       Ring size in in bytes. 
    * @param   ringElementSize   Size of each element in ring 
    *   						 (stored as the power of 2 for
    *   						 divide operations)
    * @param   hostWp            Write pointer in host address space. 
    * @param   hostRp            Read pointer in host address space. 
    * @param   hostPp            Processing pointer in host address 
    *   						 space.
    * @param   converToDevSpace  Flag to indicate if conversion to 
    *                            device address space is needed.
    *
    * @return  TRUE for success, FALSE for failure.
   */
   uint8_t init(__packed uint64_t &hostBaseAddress, 
                __packed uint64_t &sizeInBytes, 
                uint8_t           ringElementSize_a, 
                __packed uint64_t &hostWp, 
                boolean           convertToDeviceSpace);
   
   /**
    * @brief   Set ring write index. 
    *
    * @param   hostWpLsb   Write pointer LSB in host address space. 
    *
    * @return  return new index or error indication (negative number). 
   */
   int32_t  setWiLsb(uint32_t hostWpLsb); 

   /**
    * @brief   Set ring write index. 
    *
    * @param   index   Index into the ring. 
    *
    * @return  return new index or error indication (negative number). 
   */
   int32_t  setWi(uint32_t index);

   /**
    * @brief   Set ring read index. 
    *
    * @param   index   Index into the ring. 
    *
    * @return  return new index or error indication (negative number). 
   */
   int32_t  setRi(uint32_t index);

   /**
    * @brief   Set ring processing index. 
    *
    * @param   index   Index into the ring. 
    *
    * @return  return new index or error indication (negative number). 
   */
   int32_t  setPi(uint32_t index);

   /**
    * @brief   Gets the read pointer
    *
    * @return  The read pointer in device address space. 
   */
   inline uint32_t getRp(void) const
   {
	   return baseAddress + (ri << ringElementSize);
   }

   /**
    * @brief   Gets the Write pointer
    *
    * @return  The Write pointer in device address space. 
   */
   inline uint32_t getWp(void) const
   {
	   return baseAddress + (wi << ringElementSize);
   }

      /**
    * @brief   Gets the Processing pointer
    *
    * @return  The Processing pointer in device address space. 
   */
   inline uint32_t getPp(void) const
   {
	   return baseAddress + (pi << ringElementSize);
   }

   /**
    * @brief   Gets the Write Index
    *
    * @return  The write index of the ring
   */
   inline uint16_t getWi(void) const
   {
	   return wi;
   }

   /**
    * @brief   Gets the Read Index
    *
    * @return  The Read index of the ring
   */
   inline uint16_t getRi(void) const
   {
	   return ri;
   }

   /**
    * @brief   Gets the Processing Index
    *
    * @return  The processing index of the ring
   */
   inline uint16_t getPi(void) const
   {
	   return pi;
   }

   /**
    * @brief   Gets the Size of the Ring
    *
    * @return  The Size of the ring
   */
   inline uint16_t getRingSize(void) const
   {
	   return size;
   }

   /**
    * @brief   Advance the read index. 
    *
    * @param   elemCount   Number of ring elements to advance the 
    *                      read index.
    *
    * * @return  The new read index.
   */
   uint16_t advanceRi(uint32_t elemCount);

   /**
    * @brief   Advance the write index. 
    *
    * @param   elemCount   Number of ring elements to advance the 
    *                      write index.
    *
    * * @return  The new write index.
   */
   uint16_t advanceWi(uint32_t elemCount);

   /**
    * @brief   Advance the processing index. 
    *
    * @param   elemCount   Number of ring elements to advance the 
    *                      processing index.
    *
    * * @return  The new processing index.
   */
   uint16_t advancePi(uint32_t elemCount);

   /**
    * @brief   Gets the number consecutive elements pending in ring. 
    *
    * @return  The number consecutive pending elements. 
    * 
    * @note The function takes into account the QMB limitations in order to allow consecutive read of ring elements by QMB
   */
   uint32_t getNumConsecutivePendElem(void) const;

   /**
    * @brief   Gets the number consecutive elements that can be 
    *   	   written in ring.
	*
	* @return  The number consecutive elements that can be written
	* 
	* @note The function takes into account the QMB limitations in order to allow consecutive read of ring elements by QMB
   */
   uint32_t getNumConsecutiveWritableElem(void) const;

   /**
    * @brief   Convert index of ring to pointer. 
    *
    * @param   elementIndex   index to convert. 
    *
    * @return  Address in host address space.
   */
   uint64_t convertIndexToPointer(uint16_t elementIndex) const;

   /**
    * @brief   Gets the consecutive index. 
    *
    * @param   index The current index. 
    *
    * @return  The next index. 
   */
   inline uint16_t getNextIndex(uint16_t index) const
   {
      return (index + 1) % size;
   }

   /**
    * @brief   Log the state of the ring 
    *
    * @param   actualReadPointer Actual read pointer (could be the 
    *             same as the read pointer on the ring)
    * @param   pRingStats        Pointer to the statistics strucure
    * 
   */
   void logRingState
   (
     uint32_t         actualReadPointer,
     IpaHwRingStats_t *pRingStats
   );

   uint32_t hostBaseAddressLsb; //ring base address LSB in host address space
   uint32_t baseAddress;       //ring base address in device address space
   uint16_t baseDistanceFromBoundaryInIndex;//distance of device base address from boundary limit
   uint16_t ri;                //read index in elements unit
   uint16_t wi;                //write index in elements unit 
   uint16_t pi;                //processing index in element unit
   uint16_t size;              //ring size in elements  unit
   uint8_t  ringElementSize;   //Size of each ring element
};

//#pragma pack(pop) /* Revert alignment to what it was previously*/

#endif /* RING_H_ */
