/*=========================================================================*//**
    @file  ipa_ucp.h

    @brief Declares the uCP interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/
#ifndef IPA_UCP_H
#define IPA_UCP_H

#include "global_defs.h"

#ifdef UC_FEATURE_XLAT

/**
 * @brief   A struct that is copied to the uC in case a Packet Processing Command is issued.
*/
typedef struct 
{
	/* Word 0 */
	uint16 commandId;        /**< uC processing command id */
    uint16 reserved_03_02;

    /* Word 1 */
	uint8* pPacket;          /**< Input: Pointer to the start of IP header / offset after L2 header removal.
	                              Output: Packet buffer changes, such as header removal, will be reflected 
	                              by changes to this pointer.*/

    /* Word 2 */
	uint8* pNewHdr;          /**< Input + Output: Pointer to the start of the inserted template header.
                                  Header buffer changes, such as removing the start of the inserted header, 
                                  will be reflected by changes this pointer.*/

    /* Word 3 */
	uint32 procParams;       /**< Input only:
	                              For MAPT FMR/BMR UL will contain: PSID_PortOffset, PSID_BitSize, EA_Start_BitOffset, 
	                              EA_V4_Suffix_BitSize.
	                              For MAPT FMR/BMR DL will contain: PSID_PortOffset, PSID_BitSize 
	                              (for performing PSID consistency check verification).
	                              For MAPT DMR or CLAT UL&DL will contain: BRPrefix_LengthInBytes.
	                              NA for Ethernet Bridging 
                                  Used for L2TP header add and remove*/

    /* Word 4 */
	uint8* pPacketPayload;   /**< Input only: Pointer to packet's payload/transport header.*/

    /* Word 5 */
	uint8* pPacketL2;        /**< Input only: Pointer to L2 header of the packet / start of the original packet buffer
								 as if no header removal took place.
                                  Note: This addr will be same as gPacketProcessingContentPacketContent*/

    /* Word 6 */
	uint8* pPacketFrag;      /**< Input only: 0 - not a fragment. Any non zero value - fragment
	                              For IPv6 packet it is a pointer to IPv6 fragment ext header of the packet
	                              For IPv4 packet, any non zero value may be set for a fragment*/

    /* Word 7 */
	uint32 protocol;         /**< Input only: Packet's v4 protocol or last IPv6 next header's protocol, 
	                              ideally the transport layer protocol.*/

    /* Word 8 */
	uint32 newHdrLen;        /**< Input + Output: Size of the inserted template header in bytes
	                              May be used to reduce the size of the inserted template header.*/

    /* Word 9 */
	uint8* pPacketStatus;    /**< Start address for packet status*/

    /* Word 10 */
	uint8* pPacketOrig;      /**< Absolute address of packet in IPA RAM */
} PacketHeaderProcessingContextType;

/**
 * @brief   initialize uCP processing
*/
void UCP_Init(void);

/**
 * @brief  Handles the uCP Interrupt
*/
void UCP_handle_irq(void);

#ifdef UC_FEATURE_UT
/**
 * @brief   IRQ Handler for IPA0 Interrupt 
*/
void ipa1Int_Handler(void) __irq;
#endif /* UC_FEATURE_UT */

#endif /* UC_FEATURE_XLAT */

#endif /* IPA_UCP_H */





