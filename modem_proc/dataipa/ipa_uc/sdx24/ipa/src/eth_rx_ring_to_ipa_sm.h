#ifndef ETH_RX_RING_TO_IPA_SM_H_
#define ETH_RX_RING_TO_IPA_SM_H_
#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "comdef.h"

#ifdef UC_FEATURE_ETH
/*------------------------------------------------------------------------------
  Enumeration for the different states of  ETH_RX_RING_SM
------------------------------------------------------------------------------*/
typedef enum{
  ETH_RX_RING_TO_IPA_STATE_UNINITIALIZED   = 0x0,
  ETH_RX_RING_TO_IPA_STATE_ERROR           = 0x1,

  //All Running states have bit 5 set to 1
  ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_ETH_INT= 0x11,
  ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_QMB    = 0x12,
  ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_GSI    = 0x13,
  
  ETH_RX_RING_TO_IPA_STATE_INVALID         = 0x20
} eth_rx_ring2Ipa_sm_state_type;

#define RX_RING_TO_IPA 1
#define RX_BUFF_POOL   2


/*
  * Function Name : eth_rx_ring2Ipa_sm_init_ch
  * Functionality    :  Performs the init functionality of the Ring to IPA state machine
  * Args                 : Index in to the sm_array for Rx ring2IPA,
  *                      : Buff pool base pa : Rx Buffer pool base physical address in DDR 
  *                      : Number of buffers : Size of Rx Buffer pool array
  *                      : vir_ch_idx : handle in to the GSI 
  *                      : ipa_to_ring_idx : index into the SM for ipa_to_ring for this channel
  * Return type      : Uint8_t  0 : Success
  *                  :          1 : Failure
 */

uint8_t                       eth_rx_ring2Ipa_sm_init_ch ( uint8_t *index,
                                                     uint64_t   buff_pool_base_pa,
                                                     uint16_t   num_buffers,
                                                     uint8_t    vir_ch_idx,
                                                     uint8_t    ipa_to_ring_idx
                                                    );
/*******************************************************************************
  * Function Name    : eth_rx_ring_to_ipa_sm_deinit_ch
  * Functionality    :  Performs the init functionality of the Ring to IPA state machine
  * Args             : Index in to the sm_array,
  * Return type      : None
 *********************************************************************************/

void                          eth_rx_ring2Ipa_sm_deinit_ch(uint8_t index);

eth_rx_ring2Ipa_sm_state_type eth_rx_ring2Ipa_get_curr_state(uint8_t index);
void eth_rx_ring2Ipa_sm_init();

void                          eth_rx_ring2Ipa_process_qmb_completion(uint8_t index);
void                          eth_rx_ring2Ipa_process_int(uint8_t index);
void                          eth_rx_ring2Ipa_process_gsi_avail(uint8_t index);

#endif //UC_FEATURE_ETH
#endif 