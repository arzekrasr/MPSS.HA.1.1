#ifndef ETH_TX_RING_TO_BUFF_SM_H_
#define ETH_TX_RING_TO_BUFF_SM_H_
#include "global_defs.h"
#include "ipa_hw_interface.h"
#include "comdef.h"

#ifdef UC_FEATURE_ETH 
void    eth_tx_ring_to_buff_sm_deinit_ch(uint8_t index);
void    eth_tx_ring_to_buff_sm_init(uint8_t index , uint8_t ipa2ringidx);
void    eth_tx_ring_to_buff_handle_qmb(uint8_t index);
void    eth_tx_ring_to_buff_sm_process_int(uint8_t index);

#endif //UC_FEATURE_ETH
#endif /*ETH_TX_RING_TO_BUFF_SM_H_ */
