/*=========================================================================*//**
    @file  mmio.h

    @brief Declares the MMIO driver interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef MMIO_H_
#define MMIO_H_

#include "global_defs.h"
#include "mhi.h"
#include "qmb.h"

typedef enum 
{
	MMIO_EVENT_RING,   
	MMIO_CHANNEL
} MMIO_TYPE;

typedef struct MmioHostMemoryConfig_t
{
   uint64_t hostCtrlBaseAddress;       //base address of descriptors pool in host address space
   uint64_t hostCtrlLimitAddress;      //upper address of descriptors pool in host address space
   uint64_t hostDataBaseAddress;       //base address of data buffers pool in host address space
   uint64_t hostDataLimitAddress;      //upper address of data buffers pool in host address space
} MmioHostMemoryConfig_t;

/**
 * @brief   Initialize MMIO module
 *
 * @param   mmioBaseAddress     The MMIO registers base address in device address space.
 * @param [out]   hostMemConfig  The host memory configuration returned to caller 
 *
 * @note This service will be called after receiving IPA_CPU_2_HW_CMD_MHI_INIT command from CPU
*/
void MMIO_Init(uint32_t mmioBaseAddress,  MmioHostMemoryConfig_t* hostMemConfig);

/**
 * @brief   Convert addresses provided by MMIO_Init to device address space. 
 *
 * @pre MMIO_Init and SERVICES_InitAddressConversion shall be called before calling to this service
*/
void MMIO_UpdateAddresses(void);

/**
 * @brief   Get context of channel or event ring from context array. 
 *
 * @param   ringType        Type of the ring (event ring or channel). 
 * @param   nObject         The object id (nChannel or nEvent). 
 * @param [out] context     pointer for buffer to hold the context. 
 * @param   qmbParam        The parameters to provide to QMB driver. This parameter would be returned with the notification sent from QMB.
 *                          In case qmbParam.context is UNDEFINED reading of context would be performed in synchronous way.
 *                          In other cases reading would be invoked synchronously (completion is reported by QMB notification)
*/
void MMIO_GetContextArrayElement(MMIO_TYPE ringType, uint8_t nObject, void* context, const QmbNotifParams_t &qmbParam);

/**
 * @brief   Write ring read pointer to the context array. 
 *
 * @param   ringType        Type of the ring (event ring or channel). 
 * @param   nObject         The object id (nChannel or nEvent). 
 * @param   rp              The read pointer. 
 * @param   qmbParam        The parameters to provide to QMB driver. This parameter would be returned with the notification sent from QMB.
 *                          In case qmbParam.context is UNDEFINED reading of context would be performed in synchronous way.
 *                          In other cases reading would be invoked synchronously (completion is reported by QMB notification)
*/
void MMIO_SetRingReadPointer(MMIO_TYPE ringType, uint8_t nObject, uint64_t rp, const QmbNotifParams_t &qmbParam);

#ifdef UC_ENABLE_MHI_DL_UL_SYNC
/**
 * @brief   Read ring write pointer from the context array. 
 *  
 * @param   isChannel   Type of the ring (event ring or 
 *                      channel).
 * @param   nChannel    The channel index. 
 * @param   wp          Local address location to store the 
 *                      write pointer.
 * @param   qmbParam    The parameters to provide to QMB driver. This parameter would be returned with the notification sent from QMB.
 *                      In case qmbParam.context is UNDEFINED reading of context would be performed in synchronous way.
 *                      In other cases reading would be invoked
 *                      asynchronously (completion is reported
 *                      by QMB notification)
*/
void MMIO_GetRingWritePointer(uint8_t isChannel, uint8_t nObject, uint32_t *wp, const QmbNotifParams_t &qmbParam);
#endif /* UC_ENABLE_MHI_DL_UL_SYNC */

/**
 * @brief   Write channel state to channel context array. 
 *
 * @param   nChannel    The channel index. 
 * @param   newState    New channel state. 
 * @param   qmbParam    The parameters to provide to QMB driver. This parameter would be returned with the notification sent from QMB.
 *                      In case qmbParam.context is UNDEFINED reading of context would be performed in synchronous way.
 *                      In other cases reading would be invoked synchronously (completion is reported by QMB notification)
*/
void MMIO_SetChannelState(uint8_t nChannel, uint8_t *newState, const QmbNotifParams_t &qmbParam);

#endif /* MMIO_H_ */
