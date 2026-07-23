#ifndef ETH_TX_BUFF_TO_IPA_SM_H
#define ETH_TX_BUFF_TO_IPA_SM_H


#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "comdef.h"

#ifdef UC_FEATURE_ETH
/*------------------------------------------------------------------------------
  Enumeration for the different states of TX_BUFF_TO_IPA_SM
------------------------------------------------------------------------------*/
typedef enum
{
  Tx_BUFF_TO_IPA_STATE_UNINITIALIZED   = 0x0,
  Tx_BUFF_TO_IPA_STATE_INITED_DISABLED = 0x1,

  Tx_BUFF_TO_IPA_STATE_ERROR           = 0x4,

  //Running states have bit 5 set to 1
  Tx_BUFF_TO_IPA_STATE_RUN             = 0x11,
  /* transient state while processing buff cache
  It will move to WAIT_QMB or WAIT REFILL after */

  Tx_BUFF_TO_IPA_STATE_RUN_WAIT_REFILL = 0x12,
  /* can be in state REFILL when 
  a) GSI FIFO does not have any free space to add new descriptors
  b) buff pool does not have any free elements that can be brought 
  into cache */
  Tx_BUFF_TO_IPA_STATE_RUN_WAIT_QMB    = 0x13,
  /* while SM is waiting for buff pool 
  elems to be brought from DDR to cache */

  Tx_BUFF_TO_IPA_STATE_INVALID         = 0x20
} tx_buff2Ipa_state_type;
  



void                         eth_tx_buff2Ipa_sm_deinit_ch(uint8_t index);

void                         eth_tx_buff2Ipa_sm_init();


void                         eth_tx_buff2Ipa_handle_qmb(uint8_t index);
uint8_t                      eth_tx_buff2Ipa_sm_init_ch(uint8_t *index,
                                        uint64_t buff_pool_base_pa,
                                        uint16_t num_buffers,
                                        uint8_t  vir_ch_idx,
                                        uint8_t ipa_to_ring_idx
                                        );
void                         eth_tx_buff2Ipa_smhandle_gsi_avail_notif(uint8_t index);
void                         eth_tx_buff2Ipa_advanceWp(uint8_t index,uint8_t elemCount);
tx_buff2Ipa_state_type	     eth_tx_buff2Ipa_get_state(uint8_t index);

#endif //UC_FEATURE_ETH

#endif /* ETH_TX_BUFF_TO_IPA_SM_H */