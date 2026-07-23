
/****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2017 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
 
   
------------------------------------------------------------------------------*/

#ifndef IPA_HW_INTERFACE_ETH_H_
#define IPA_HW_INTERFACE_ETH_H_
#include "ipa_hw_interface.h"

#define IPA_HW_INTERFACE_ETH_VERSION            0x0001     /**< IPA HW to IPA Driver eth interface version*/

#define IPA_HW_MAX_ETH_TX_CHANNELS              1
#define IPA_HW_MAX_ETH_RX_CHANNELS              1
#define IPA_HW_MAX_ETH_CHANNELS                 IPA_HW_MAX_ETH_TX_CHANNELS + IPA_HW_MAX_ETH_RX_CHANNELS


#define IPA_HW_ETH_MAX_CMD_SIZE                 sizeof(IpaHwEthSetUpCmdData_t)

/* Data structures for CPU->HW ETH commands*/

/**
 * @brief   Structure holding the parameters for IPA_CPU_2_HW_CMD_ETH_TX_SET_UP command.
 *          Parameters are sent as pointer thus should be reside in address accessible to HW
*/
typedef struct IpaHwEthSetUpCmdData_t

{
   uint32_t ring_base_pa;       /**< This is the physical address of the base of the Tx/Rx ETH ring */
   uint32_t buff_pool_base_pa;  /**< This is the physical address of the base of the Tx/Rx buffer pool */

   uint16_t eth_ring_elems;      /**< This is the number of elements in Tx/Rx ETH ring                             */
   uint16_t num_buffers;        /**< Rx/tx_buff_pool_ size */
   
   uint32_t control_reg_pa ;    /** This is the physical address of the Tx/Rx control register 
                                    TX: EMAC_DMA_CH1_CONTROL ,RX: EMAC_DMA_CH0_CONTROL      */

   uint8_t  ipa_pipe_number;     /**< This is the IPA pipe number that has to be used for the Tx/Rx path */
   uint8_t  dir;                 /** Direction */
   uint16_t data_buff_size;      /**< This is the size of the each data buffer allocated in DDR */
 
}IpaHwEthSetUpCmdData_t;

/**
 * @brief   Structure holding the parameters for 
 *          Eth Tear down command data params
*/
typedef union IpaHwEthCommonChCmdData_t
{
   struct IpaHwEthCommonChCmdParams_t
   {
      uint32_t  ipa_pipe_number :8;  /**< The IPA pipe number. This could be Tx or an Rx pipe */      
      uint32_t  reserved        :24;
   }params;
   uint32_t raw32b;
}IpaHwEthCommonChCmdData_t;

typedef IpaHwEthCommonChCmdData_t IpaHwEthTearTownCmdData_t;


/**
 * @brief   Values that represent the ETH commands from CPU (IPA
 *          Driver) to IPA HW. 
*/


/**
 * @brief   List of ETH Channel error types. This is present in 
 *          the event param.
*/
typedef enum
{
   IPA_HW_ETH_CH_ERR_NONE                             = 0,   /**< No error persists.  */
   IPA_HW_ETH_TX_RING_WP_UPDATE_FAIL                  = 1,   /**< Write pointer update failed in Tx Completion ring */
   IPA_HW_ETH_TX_FSM_ERROR                            = 2,   /**< Error in the state machine transition */
   IPA_HW_ETH_TX_COMP_RE_FETCH_FAIL                   = 3,   /**< Error while calculating num RE to bring */
   IPA_HW_ETH_RX_RING_WP_UPDATE_FAIL                  = 4,   /**< Write pointer update failed in Rx ring */
   IPA_HW_ETH_RX_FSM_ERROR                            = 5,   /**< Error in the state machine transition */
   IPA_HW_ETH_RX_CACHE_NON_EMPTY                      = 6,
   IPA_HW_ETH_CH_ERR_RESERVED                         = 0xFF /**< Reserved - Not available for CPU to use */
}IPA_HW_ETH_CH_ERRORS;
/**
 * @brief   Values that represent eth channel state machine. 
 *          These states apply to both Tx and Rx paths. These do
 *          not reflect the sub-state the state machine may be
 *          in.
 *          
*/

typedef enum
{
	IPA_HW_ETH_CHANNEL_STATE_INITED_DISABLED = 1,  /**< Channel is initialized but disabled       */
	IPA_HW_ETH_CHANNEL_STATE_RUNNING         = 2,  /**< Channel is running. Entered after SET_UP_COMMAND is processed successfully */
	IPA_HW_ETH_CHANNEL_STATE_ERROR           = 3,  /**< Channel is in error state */
	IPA_HW_ETH_CHANNEL_STATE_INVALID         = 0xFF /**< Invalid state. Shall not be in use in operational scenario  */
}IPA_HW_ETH_CHANNEL_STATES;

/**
 * @brief   Structure holding the parameters for 
 *          IPA_HW_2_CPU_EVENT_ETH_ERROR event. The
 *          parameters are passed as immediate params in the
 *          shared memory
*/
typedef union IpaHwETHErrorEventData_t
{
   struct IpaHwETHErrorEventParams_t
   {
      uint32_t  eth_error_type  :8;  /**< The type of ETH error (IPA_HW_ETH_ERRORS) */      
      uint32_t  reserved        :8;  /**< Reserved */
      uint32_t  ipa_pipe_number :8;  /**< IPA pipe number on which error has happened. Applicable only if error type indicates channel error */
      uint32_t  eth_ch_err_type :8;  /**< Information about the channel error (if available) */

   }params;
   uint32_t raw32b;
}IpaHwETHErrorEventData_t;

/**
 * @brief   List of ETH error types. This is present in the 
 *          event param.
*/
typedef enum
{
   IPA_HW_ETH_ERROR_NONE              = 0, /**< No error persists.  */
   IPA_HW_ETH_CHANNEL_ERROR           = 1  /**< Error is spcific to channel */
}IPA_HW_ETH_ERRORS;

/**
 * @brief   Values that represent ETH related HW event to be 
 *          sent to CPU.
*/
typedef enum
{
   IPA_HW_2_CPU_EVENT_ETH_ERROR       = FEATURE_ENUM_VAL(IPA_HW_FEATURE_ETH, 0),   /**< Event to specify that HW detected an error in WDI */
}IPA_HW_2_CPU_ETH_EVENTS;

/**
 * @brief   Structure holding the ETH Rx channel structures 
 *          Ensure that this is always word aligned 
*/


typedef struct IpaHwStatsETHChInfoData_t
{
   //Packet related statistics
   uint32_t  num_pkts_processed;   /**< Number of packets processed - cumulative    */

   //Ring related statistics
   IpaHwRingStats_t ring_stats;

   // GSI related stats
   IpaHwGsiStats_t  gsi_stats;

   //FW related stats
   uint32_t         num_db;               /**< Number of times the doorbell was rung       */
   uint32_t         num_qmb_int_handled;  /**< Number of QMB interrupts handled  */  
   uint32_t         ipa_pipe_number ;  /**< The IPA pipe number. This could be Tx or an Rx pipe */      

}IpaHwStatsETHChInfoData_t;


/**
 * @brief   Structure holding the ETH channel structures 
 *           
*/
typedef struct IpaHwStatsETHInfoData_t
{
   IpaHwStatsETHChInfoData_t rx_ch_stats[IPA_HW_MAX_ETH_RX_CHANNELS];
   IpaHwStatsETHChInfoData_t tx_ch_stats[IPA_HW_MAX_ETH_TX_CHANNELS];   
}IpaHwStatsETHInfoData_t;

#endif //IPA_HW_INTERFACE_ETH_H_
