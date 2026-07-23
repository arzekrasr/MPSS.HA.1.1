/*=========================================================================*//**
    @file  ipa_hw_interface_i.h

    @brief IPA HW Internal interface
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
 
    $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/50m/src/ipa_hw_interface_i.h#1 $
------------------------------------------------------------------------------*/

#ifndef IPA_HW_INTERFACE_COMMON_I_H_
#define IPA_HW_INTERFACE_COMMON_I_H_
#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "ipa_hw_interface_mhi.h"
#include "ipa_hw_interface_wdi.h"
#include "ipa_hw_interface_zip.h"

#define IPA_HW_MAX_CMD_SIZE (((IPA_HW_COMMON_MAX_CMD_SIZE > IPA_HW_MHI_MAX_CMD_SIZE) && (IPA_HW_COMMON_MAX_CMD_SIZE > IPA_HW_WDI_MAX_CMD_SIZE)) ? IPA_HW_COMMON_MAX_CMD_SIZE :\
                             ((IPA_HW_MHI_MAX_CMD_SIZE > IPA_HW_WDI_MAX_CMD_SIZE)? \
                              IPA_HW_MHI_MAX_CMD_SIZE : IPA_HW_WDI_MAX_CMD_SIZE))

#ifdef UC_FEATURE_RPM_CLK_GATE
#define RPM_CLK_GATE_MBOX_GRP        1
#define RPM_CLK_GATE_RESP_MBOX_NUM  17
#define RPM_CLK_GATE_RESP_MBOX_IDX (RPM_CLK_GATE_RESP_MBOX_NUM % 16)
#define RPM_CLK_GATE_RESP_SUCCESS  0xFADEFADE //Bit pattern to identify that CLK Gate Seq is done

enum rpm_clk_request_type {
  RPM_INVALID_REQ = 0x0,
  RPM_CLK_GATE_REQ,
  RPM_CLK_UNGATE_REQ
};
#endif /* UC_FEATURE_RPM_CLK_GATE */

//#pragma pack(push,1) /*Save previous, and turn on 1 byte alignment*/

/**
 * @brief   128B shared memory located in offset zero of SW Partition in IPA SRAM. 
 * @note    The shared memory is used for communication between IPA HW and CPU. 
 *          This is an internal structure as seen by uC 
 *                                                                              
*/
typedef PACK(struct) IpaHwSharedMemeMapping_t
{
   /*word 0 */
   uint8_t  cmdOp;          /**< CPU->HW command opcode. See IPA_CPU_2_HW_COMMANDS */
   uint8_t  reserved_01;
   uint16_t reserved_03_02;
   /*word 1 & 2 */
   uint32_t cmdParams_lo;        /**< CPU->HW command parameter. The parameter filed can hold 32 bits of parameters (immediate parameters) and point on structure in system memory (in such case the address must be accessible for HW) */
   uint32_t cmdParams_hi;        /**< CPU->HW command parameter. The parameter filed can hold 32 bits of parameters (immediate parameters) and point on structure in system memory (in such case the address must be accessible for HW) */
   /*word 3 */
   uint8_t  responseOp;       /**< HW->CPU response opcode. See IPA_HW_2_CPU_RESPONSES */
   uint8_t  reserved_0D;
   uint16_t reserved_0F_0E;
   /*word 4 */
   uint32_t responseParams;   /**< HW->CPU response parameter. The parameter filed can hold 32 bits of parameters (immediate parameters) and point on structure in system memory*/
   /*word 5 */
   uint8_t  eventOp;          /**< HW->CPU event opcode. See IPA_HW_2_CPU_EVENTS */
   uint8_t  reserved_15;
   uint16_t reserved_17_16;   
   /*word 6 */
   uint32_t eventParams;      /**< HW->CPU event parameter. The parameter filed can hold 32 bits of parameters (immediate parameters) and point on structure in system memory*/
   /*word 7 */
   uint32_t firstErrorAddress;  /**< Contains the address of first error-source on SNOC */
   /*word 8 */
   uint8_t  hwState;            /**< State of HW. The state carries information regarding the error type. See IPA_HW_MHI_ERRORS */
   uint8_t  warningCounter;     /**< The warnings counter. The counter carries information regarding non fatal errors in HW */
   uint16_t reserved_23_22;
   /*word 9 */
   uint16_t interfaceVersionCommon; /**< The Common interface version as reported by HW*/
   uint16_t reserved_27_26; 	  
   /*word 10 */
   uint16_t interfaceVersionMhi;   /**< The MHI interface version as reported by HW*/  	  
   uint8_t  mhiState;              /**< Overall MHI state */  	  
   uint8_t  reserved_2B;
   /*word 11 */
   uint8_t mhiCnl0State;      /**< State of MHI channel X. The state carries information regarding the error type. See IPA_HW_MHI_CHANNEL_STATES */
   uint8_t mhiCnl1State;
   uint8_t mhiCnl2State;
   uint8_t mhiCnl3State;
   /*word 12 */
   uint8_t mhiCnl4State;
   uint8_t mhiCnl5State;
   uint8_t mhiCnl6State;
   uint8_t mhiCnl7State;
   /*word 13 */
   uint32_t reserved_37_34;
   /*word 14 */
   uint32_t reserved_3B_38;
   /*word 15 */
   uint32_t reserved_3F_3C;

   /*word 16 */
   uint16_t interfaceVersionWdi;
   uint16_t reserved_43_42;

   /*word 17*/
   uint8_t  wdi_tx_ch_0_state;
   uint8_t  wdi_rx_ch_0_state;
   uint16_t reserved_47_46;
}IpaHwSharedMemeMapping_t;

#ifdef UC_FEATURE_UT
/**
 * @brief   Test Commands
*/
typedef enum
{
   IPA_HW_TEST_CMD_NONE, 	      /**< No Test to perform  */
   IPA_HW_TEST_CMD_XLAT 	      /**< Perform xlat related test */
}IPA_HW_UT_TEST_CMDS;

/**
 * @brief   This shared memory is used for unit testing purposes 
 *          to communicate with Q6. 128B shared memory located
 *          in offset zero of SW Partition in IPA SRAM
 * @note    First 64 bytes is already used up in production code
 *                                                                              
*/
typedef struct IpaHwSharedMemUTMapping_t
{
   /*word 0 - word 15*/
   uint32_t reserved_fields[16];
   /*word 16 */
   uint32_t test_cmd;            /**< Test Cmd to indicate the type of test being performed */
   /*word 17 */
   uint32_t test_param1;
   /*word 18 */
   uint32_t test_param2;
   /*word 19 */
   uint32_t test_param3;
   /*word 20 */
   uint32_t test_param4;

}IpaHwSharedMemUTMapping_t;
#endif /* UC_FEATURE_UT */

/**
 * @brief   Global Structure holding the entire statistics information
*/
typedef PACK(struct) IpaHwStatsInfoData_t
{
   IpaHwStatsCommonInfoData_t commonStats;    /**< common statistics info of hw */
#ifdef UC_FEATURE_MHI
   IpaHwStatsMhiInfoData_t    mhiStats;       /**< MHI statistics info */  
#endif //UC_FEATURE_MHI
#ifdef UC_FEATURE_WDI
   IpaHwStatsWDIInfoData_t    wdiStats;       /**< WDI statistics info */
#endif //UC_FEATURE_WDI
#ifdef UC_FEATURE_ZIP
   IpaHwStatsZipInfoData_t    zipStats;       /**< zip statistics info */  
#endif //UC_FEATURE_ZIP
}IpaHwStatsInfoData_t;

/**
 * @brief   Global Structure holding the entire config information
*/
typedef PACK(struct) IpaHwConfigInfoData_t
{
   IpaHwConfigMhiInfoData_t    mhiConfig;       /**< MHI Config info */  
}IpaHwConfigInfoData_t;


/**
 * @brief   Alias internal Config Structure to external
 *          IpaHwConfigMhiCnlInfoData_t structure
*/
typedef PACK(struct) IpaHwCfgMhiCnlInfoData_t
{
   uint16_t transferRingSize;      /**< The Transfer Ring size in terms of Ring Elements */
   uint8_t nChannel;               /**< The transfer Ring channel number as defined by host */
   uint8_t eventRingIndex;         /**< The Event Ring Index associated with this Transfer Ring */
   uint8_t nPipe;                  /**< The BAM Pipe associated with this channel */
   uint8_t isOutChannel;           /**< Indication for the direction of channel */
   uint8_t reserved_0;              /** Reserved byte for maintaining 4byte alignment */
   uint8_t reserved_1;              /** Reserved byte for maintaining 4byte alignment */
}IpaHwCfgMhiCnlInfoData_t;

//#pragma pack(pop) /* Revert alignment to what it was previously*/


#define gDbgEvtLog (*((IpaHwEventLogInfoData_t*)IPA_HW_SRAM_DEBUG_EVENT_ADDR))                        /**< Debug event payload */
#define IPA_HW_SRAM_IPA_STATS_ADDR (IPA_HW_SRAM_DEBUG_EVENT_ADDR + sizeof(IpaHwEventLogInfoData_t))   /**< Location of the statistics strucure */
#define gIpaStats (*((IpaHwStatsInfoData_t*)IPA_HW_SRAM_IPA_STATS_ADDR))                              /**< Statistics Information */
extern IpaHwConfigInfoData_t gIpaConfig;   /**< Config Information */

#define SRAM_UC_MEM_PARTITION_SIZE 640  //offset 0 to offset 640 bytes belong to uC in SRAM
#define SRAM_OVERRUN_CHECK(condition) ((void)sizeof(char[1 - 2*!!(condition)]))


#ifdef UC_SW_WA_PCIE_L1SS
/**
 * @brief   WA to read the PCIe Vendor ID register so the 
 *          previous write transaction is sent over the PCIe
 *          Link
 * 
*/
void ipa_readPcieVendId(void);

#endif //UC_SW_WA_PCIE_L1SS

#ifdef UC_FEATURE_RPM_CLK_GATE
/**
 * @brief   Processes RPM notifcation that indicates Clk 
 *          Gate/Ungate request
 * 
*/
void ipa_process_rpm_notif(uint8_t request_type);
#endif /* UC_FEATURE_RPM_CLK_GATE */

#endif /* IPA_HW_INTERFACE_COMMON_I_H_ */
