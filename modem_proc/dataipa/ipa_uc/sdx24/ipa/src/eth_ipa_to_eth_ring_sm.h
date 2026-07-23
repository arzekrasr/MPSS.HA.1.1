#ifndef ETH_IPA_TO_RING_SM_H_
#define ETH_IPA_TO_RING_SM_H_

#include "global_defs.h"
#include "comdef.h"

#ifdef UC_FEATURE_ETH
/*------------------------------------------------------------------------------
  Enumeration for the different states of  ETH_TX_RING_SM
------------------------------------------------------------------------------*/
typedef enum
{
  ETH_TX_RING_STATE_UNINITIALIZED   = 0x0,
  ETH_TX_RING_STATE_INITED_DISABLED = 0x1,
  ETH_TX_RING_STATE_ERROR           = 0x3,

  //All Running states have bit 5 set to 1
  ETH_TX_RING_STATE_RUN_WAIT_ETH_INT  = 0x11,
  ETH_TX_RING_STATE_RUN_WAIT_QMB      = 0x12,
  
  ETH_TX_RING_STATE_INVALID           = 0x20
}eth_tx_ring_to_buff_sm_state_type;

void               eth_ipa_to_ring_sm_init(void);
uint8_t            eth_ipa_to_ring_get_NumConsecPendElem(uint8_t index);
void               eth_ipa_to_ring_handle_qmb_completion(uint8_t index);

void               eth_ipa_to_ring_sm_handle_gsi_int(uint8_t index);
uint8_t            eth_ipa_to_ring_sm_init_ch();
void               eth_ipa_to_ring_advanceRp ( uint8_t index , uint8_t count);
uint32_t           eth_ipa_to_ring_get_rp ( uint8_t index);
void               eth_ipa_to_eth_ring_logRingState( uint8_t index) ;
void               eth_ipa_to_ring_sm_deinit_ch(uint8_t pipe_num);
uint8_t            eth_ipa_to_ring_get_sm_instance(uint8_t idx, uint8_t dir);
//void               eth_ipa_to_ring_read_stats_reg(  uint8_t index);

#endif //UC_FEATURE_ETH
#endif