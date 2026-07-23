/*=========================================================================*//**
    @file  eth_ipa_to_ring_sm.cpp

    @brief This file implements the State machine that manages the ipa to eth Ring state machine.
.....The ring is used by 
*/
/****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2016 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#include "global_defs.h"

#ifdef UC_FEATURE_ETH
#include "gsi.h"
#include "ring.h"
#include "cpu_comm.h"
#include "comdef.h"
#include "eth.h"
#include "doorbell.h"
#include "eth_tx_buff_to_ipa_sm.h"
#include "eth_rx_ring_to_ipa_sm.h"
#include "eth_tx_ring_to_buff_sm.h"
#include "ipa_hw_interface_offload.h"
#include "eth_ipa_to_eth_ring_sm.h"

IpaHwCpuCmdCompletedResponseData_t response ;

  //Need these to ensure that an lvalue is passed to the init function
static  uint32_t ring_base_pa     ;
static  uint32_t buff_pool_base_pa;
static  uint16_t num_buffers      ;
static  uint32_t control_pa ; //EMAC_DMA_CH0_CONTROL- RX; TX: EMAC_DMA_CH1_CONTROL
static  ETH_DIR  dir               ;
static  uint16_t ring_size        ;
//static  uint32_t Value=0;

/*------------------------------------------------------------------------------
  Macro to test if we are in a running state
------------------------------------------------------------------------------*/
#define ETH_IPA_TO_RING_SM_RUNNING_STATE_MASK 0x10

#define ETH_IPA_TO_RING_SM_IS_RUNNING_STATE(state) \
                                     (state & ETH_IPA_TO_RING_SM_RUNNING_STATE_MASK)
/*------------------------------------------------------------------------------
  Enumeration for the different states of IPA_TO_ETH_RING_SM
------------------------------------------------------------------------------*/
typedef enum{
  IPA_ETH_RING_STATE_UNINITIALIZED   = 0x0,
  IPA_ETH_RING_STATE_INITED_DISABLED = 0x1,

  IPA_ETH_RING_STATE_ERROR           = 0x4,

  //Running states have bit 5 set to 1
  IPA_ETH_RING_STATE_RUN_WAIT_GSI    = 0x12,
  IPA_ETH_RING_STATE_RUN_WAIT_QMB    = 0x13,
  
  IPA_ETH_RING_STATE_INVALID         = 0x20
} ipa_eth_ring_state_type;

typedef union  eth_desc
{
  eth_tx_normal_desc_type      tx_re_cache[ETH_IPA_MAX_NUM_DESC];
  eth_rx_normal_desc_type      rx_re_cache[ETH_IPA_MAX_NUM_DESC];
}eth_desc;
  
/*------------------------------------------------------------------------------
  Structure that defines the building blocks of the State machine that manages
  the Tx and Rx 's GSI FIFO to ETH Ring.
 
  In Tx Direction : Moves the Tx packets from IPA to Eth Host
  In Rx Direction : Moves the Free desc pointing to free buffers from Rx buff pool 
                            to Eth Host Rx Ring.
------------------------------------------------------------------------------*/
typedef struct
{
  uint8_t                      pipe_num;
  uint8_t                      vir_ch_id;
  uint8_t                      sm_idx;  
  ETH_DIR                      direction;  
  ipa_eth_ring_state_type      ring_sm_state;
  
  #ifdef UC_ENABLE_DEBUG_LOGGING
  IpaHwStatsETHChInfoData_t      *pDebug; //pointer to debug info
  #endif //UC_ENABLE_DEBUG_LOGGING
  ring_struct                   ETH_ring;
  uint16_t                      eth_re_cache_count;
  eth_desc                      eth_re_cache;
  
  uint32_t                      tail_ptr_val;
  uint32_t                      tail_ptr_base_pa;
  uint32_t                      sts_reg_base_pa;

  boolean                       recycle_mode ;
  uint8_t                       ioc_enable;
  uint32_t                      underflow_cnt;
  uint32_t                      rx_tx_stop;
  uint32_t                      fetch_state;
  uint32_t                      wait_for_status_state;
  uint32_t                      reading_data;
  uint32_t                      status_update;
  uint32_t                      suspend_state;
  uint32_t                      close_desc;
  uint32_t                      num_gsi_int_handled_while_not_in_gsi;
  uint32_t                      num_gsi_int_handled_while_wait_for_gsi;
  uint32_t                      num_gsi_int_in_non_runnning_state;
  uint32_t                      num_gsi_int_handled;

} ipa_eth_ring_sm_type;


static ipa_eth_ring_sm_type ipa_eth[IPA_HW_MAX_ETH_CHANNELS];
/* ipa_eth [0]  -> Rx channel
   ipa_eth[1] ---> Tx channel */
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////


/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_deinit_ch
  *
  * Functionality    :  Performs a reset to the state variables associated with a given
  *                     ETH channel (either Tx or Rx)
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
 *********************************************************************************/
static void eth_ipa_to_ring_deinit_ch(uint8_t   index)
{
  MemClear((uint32_t)&ipa_eth[index],sizeof(ipa_eth_ring_sm_type));
  //Restore the fields of the State machine at the index to boot-up values
  ipa_eth[index].pipe_num = GSI_INVALID_VIRT_CH;
  ipa_eth[index].vir_ch_id = GSI_INVALID_VIRT_CH;
}

/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_init
  *
  * Functionality    :  Performs the reset functionality for all channels
  *
  * Args             : None
  *
  * Return type      : None
  *
 *********************************************************************************/
static void eth_ipa_to_ring_init()
{
  for ( uint8 index = 0 ; index < IPA_HW_MAX_ETH_CHANNELS; ++index)
  {
    eth_ipa_to_ring_deinit_ch(index);  
  }
}



/*******************************************************************************
  * Function Name : eth_ipa_to_ring_sm_init
  *
  * Functionality :  Performs the power up init functionality of the 
  *                  Ring to IPA state machine
  *
  * Args          : None
  *
  * Return type   : None
  *
 *********************************************************************************/
void                eth_ipa_to_ring_sm_init(void)
{
  //Do power up init for the ring state machine

  /*----------------------------------------------------------------------------
    Initialize the global data structure containing the IPA To ETH Ring State machine
  ----------------------------------------------------------------------------*/
  eth_ipa_to_ring_init();
  eth_tx_buff2Ipa_sm_init();
  eth_rx_ring2Ipa_sm_init();
} /* eth_ipa_to_ring_sm_init() */



/*******************************************************************************
  *
  * Function Name : eth_ipa_to_ring_init_re_cache
  *
  * Functionality    :  Initialized re_cache with template data
  *
  * Args             : Index in to the sm_array,
  *                  : Direction
  *
  * Return type      : none
 *********************************************************************************/
void eth_ipa_to_ring_init_re_cache(uint8_t index, ETH_DIR direction)
{
  uint32_t     re_cache_index = 0;
  if (direction == ETH_IPA_TX)
  {
	/* Initialize RE cache using template data */
	for (re_cache_index = 0; re_cache_index < ETH_IPA_MAX_NUM_DESC ; re_cache_index++)
	{	
		ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].ttse = 0;			
		ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].fd =  1;
		ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].ld =  1;
		ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].cic=  0;
		ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].cpc=  0;
	}
  } // direction == TX
  else
  {
	for (re_cache_index = 0; re_cache_index < ETH_IPA_MAX_NUM_DESC ; re_cache_index++)
	{
	  ipa_eth[index].eth_re_cache.rx_re_cache[re_cache_index].buf1_valid = 1;
	  ipa_eth[index].eth_re_cache.rx_re_cache[re_cache_index].rsvd_2= 0;	
	  ipa_eth[index].eth_re_cache.rx_re_cache[re_cache_index].rsvd_3= 0;	  
	}
  }//diretion == RX
}

/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_determine_index
  *
  * Functionality    :  Determine the internal index to use to store the channel
  *                     info in this SM.  The same index will be used for Stats.
  *                     Even indices will be used for Rx and odd for Tx
  *                     Find an index that is currently uninitialized ( invalid ch)
  *
  * Args             : Direction 
  *
  * Return type      : uint8_t - index ( typically 0:Rx or 1:Tx)
 *********************************************************************************/
uint8_t eth_ipa_to_ring_determine_index(ETH_DIR direction)
{
  uint8_t index = (direction == ETH_IPA_TX) ? 1: 0;
  for( ; index < IPA_HW_MAX_ETH_CHANNELS; index+=2) 
  {
	if(ipa_eth[index].pipe_num == GSI_INVALID_VIRT_CH) 
	{
	  break;
	}
  }
  return index;
}


/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_enable_int  
  *
  * Functionality    : Enables interrupts on a given ETH channel. 
  * Args             : channel direction is used to decide which interrupt register needs
  *                    to be written to 
  *
  * Return type      : None
  *
*********************************************************************************/

static void  eth_ipa_to_ring_enable_int(uint8_t direction)
{

  if ( direction == ETH_IPA_RX )
  {
	  /* Enable the Rx interrupt line from Emac to IPA 
	  */
      /* IPA_INT2:
         Bit 0: IPA_IRQ_EE_UC2
         Bit 1: usb30_hbx_irq
         Bit 2: pcie_irq
         Bit 3: Ethernet_rx_irq 
      */	  
      HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 2, ETH_INT_VECTOR);
      NVIC_ClearIrq(NVIC_DRV_IPA_1_IRQ);
      
      HWIO_OUTI(IPA_UC_IPA_INT_EN_n, 2 , ETH_INT_VECTOR);
      NVIC_EnableIrq(NVIC_DRV_IPA_1_IRQ);	  
  	
  }
  else if ( direction == ETH_IPA_TX )
  {
	  /* Enable the Tx interrupt line from Emac to IPA 
	  */
      /* 
      IPA_INT1 :
      Bit 0: IPA_IRQ_EE_UC1
      Bit 1: Reserved
      Bit 2: Reserved
      Bit 3: Ethernet_tx_irq
      */
      HWIO_OUTI(IPA_UC_IPA_INT_CLR_n, 1, ETH_INT_VECTOR);
      NVIC_ClearIrq(NVIC_DRV_IPA_1_IRQ);
      
      HWIO_OUTI(IPA_UC_IPA_INT_EN_n, 1 , ETH_INT_VECTOR);
      NVIC_EnableIrq(NVIC_DRV_IPA_1_IRQ);	 	  

  }

}


/*******************************************************************************
  * Function Name : eth_ipa_to_ring_sm_init_ch
  *
  * Functionality    :  Performs the init functionality of the Ring to IPA for a
  *                     either Rx or Tx channel. It is invoked by the OFFLOAD
  *                     CHANNEL SETUP CMD and accesses the required parameters 
  *                     from a global with the command data read from shared memory
  *
  * Args             : None 
  *
  * Return type      : Uint8_t : ipa pipe number that is selected for this channel
  *
 *********************************************************************************/
uint8_t eth_ipa_to_ring_sm_init_ch()
{
  uint8_t                            index;
  uint8_t                            ret_val = GSI_INVALID_VIRT_CH;
  uint8_t                            sm_idx=0;
  IpaHwOffloadSetUpCmdData_t *cmd_params =  
                           (IpaHwOffloadSetUpCmdData_t *)(&gCpuCommDb.lastCmdData);

  const IpaHwEthSetUpCmdData_t params_ptr = 
                                   cmd_params->SetupCh_params.EthSetupCh_params  ;
  /*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

  /*
    Prepare the common part of the response
  */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_OFFLOAD_CHANNEL_SET_UP;

  //Need these to ensure that an lvalue is passed to the init function

   ring_size         = params_ptr.eth_ring_elems *ETH_IPA_NORMAL_DESC_SZ ;
   num_buffers       = params_ptr.num_buffers;
   ring_base_pa      = (IPA_WRAPPER_MSK > params_ptr.ring_base_pa) ?
					   (IPA_WRAPPER_MSK  | params_ptr.ring_base_pa):
						(params_ptr.ring_base_pa);  
   control_pa        = (IPA_WRAPPER_MSK > params_ptr.control_reg_pa) ?
					   (IPA_WRAPPER_MSK  | params_ptr.control_reg_pa):
						(params_ptr.control_reg_pa);
   buff_pool_base_pa = (IPA_WRAPPER_MSK > params_ptr.buff_pool_base_pa) ?
					   (IPA_WRAPPER_MSK  | params_ptr.buff_pool_base_pa):
						(params_ptr.buff_pool_base_pa);						
   
   dir               = (ETH_DIR)(params_ptr.dir);

  /*  Determine the index where this channels info will be stored */ 
  index = eth_ipa_to_ring_determine_index(dir);

  /* Start verifying the cmd params and processing the init*/
  do
  {

    if(index >= IPA_HW_MAX_ETH_CHANNELS) 
    {
      /*------------------------------------------------------------------------
         Index is incorrect 
      ------------------------------------------------------------------------*/    
      response.params.status = ((dir == ETH_IPA_TX )?
                                   IPA_HW_2_CPU_OFFLOAD_MAX_TX_CHANNELS:
                                   IPA_HW_2_CPU_OFFLOAD_MAX_RX_CHANNELS);

      break; 
    }
 
    if( ring_base_pa % ETH_IPA_NORMAL_DESC_SZ > 0) 
    {
      /*------------------------------------------------------------------------
            Address is not naturally aligned to ring element size or ring size is
            not an integral multiple of number of elements.
      ------------------------------------------------------------------------*/
      response.params.status = ((dir == ETH_IPA_TX )?
                                   IPA_HW_2_CPU_OFFLOAD_TX_RING_PARAMS_UNALIGNED:
                                   IPA_HW_2_CPU_OFFLOAD_RX_RING_PARAMS_UNALIGNED);

      break;
    }

      /*--------------------------------------------------------------------------
        Ensure that the Tx / Rx ETH ring size is atleast 1 element bigger than
        the number of Tx/Rx buffers available
      --------------------------------------------------------------------------*/
    if(  params_ptr.num_buffers >= (uint16_t)(params_ptr.eth_ring_elems) )
    {
      response.params.status = ((dir == ETH_IPA_TX )?
                                 IPA_HW_2_CPU_OFFLOAD_TX_RING_OVERRUN_POSSIBILITY:
                                 IPA_HW_2_CPU_OFFLOAD_RX_RING_OVERRUN_POSSIBILITY);

      break;
    }

     /*--------------------------------------------------------------------------
            Initialize the Tx/Rx eth ring
     --------------------------------------------------------------------------*/
    if (ring_init( &ipa_eth[index].ETH_ring,
		           ring_base_pa, 
		           ring_size,
		           ETH_IPA_NORMAL_DESC_SZ_IN_EXP,
		           ring_base_pa,
		           FALSE) != TRUE)
    {
      response.params.status = ((dir == ETH_IPA_TX )?
                                 IPA_HW_2_CPU_OFFLOAD_TX_RING_SET_UP_FAILURE:
                                 IPA_HW_2_CPU_OFFLOAD_RX_RING_SET_UP_FAILURE);
      break;
    }

    /*--------------------------------------------------------------------------
             Mark this index as being used
          --------------------------------------------------------------------------*/
    ipa_eth[index].pipe_num = params_ptr.ipa_pipe_number;

   
    /*--------------------------------------------------------------------------
     Initialize the IPA pipe and store the handle
     The second parameter to the init indicates the notif context which will help
     identify the handler of the GSI notification
     The third parameter indicates the notif data that will be passed back and help
     identify which index into ipa_eth, the info is for
     --------------------------------------------------------------------------*/
    if ( dir == ETH_IPA_TX )
    {
      ipa_eth[index].vir_ch_id = GSI_Channel_Init(ipa_eth[index].pipe_num, 
                                                  (uint8_t)ETH_IPA_TX_INT,
                                                   index,
                                                  GSI_DIR_PRODUCER);
     /*--------------------------------------------------------------------------
           Initialize the tail_ptr address of the ETH ring;
     --------------------------------------------------------------------------*/
		 
      ipa_eth[index].tail_ptr_base_pa    = control_pa+0x20;        

    }
    else if ( dir == ETH_IPA_RX)
    {
      ipa_eth[index].vir_ch_id = GSI_Channel_Init(ipa_eth[index].pipe_num, 
                                        (uint8_t)ETH_IPA_RX_INT,
                                         index,
                                         GSI_DIR_CONSUMER);
     /*--------------------------------------------------------------------------
           Initialize the tail_ptr address of the ETH ring;
     --------------------------------------------------------------------------*/
      ipa_eth[index].tail_ptr_base_pa    = control_pa+0x28;   

    }

   ipa_eth[index].direction = dir;
   ipa_eth[index].sts_reg_base_pa	  = control_pa+0x60;  
   ////EMAC_DMA_CH0_STATUS- RX; EMAC_DMA_CH1_STATUS - TX


    /* initialize RE Cache descriptors with template data once during setup. */
    eth_ipa_to_ring_init_re_cache(index,dir);   

    /*--------------------------------------------------------------------------
    Start the GSI channel
    --------------------------------------------------------------------------*/
    GSI_Channel_Start(ipa_eth[index].vir_ch_id, 
                    ((dir == ETH_IPA_TX)? GSI_DIR_PRODUCER: GSI_DIR_CONSUMER) );

    if ( dir  == ETH_IPA_TX )
    {  

      /*--------------------------------------------------------------------------
              Initialize the Tx Buff to IPA sm
       --------------------------------------------------------------------------*/
      if (eth_tx_buff2Ipa_sm_init_ch ( &sm_idx, 
                                       buff_pool_base_pa,
                                       num_buffers,
                                       ipa_eth[index].vir_ch_id,
                                       index)!= TRUE)
      {
        response.params.status = IPA_HW_2_CPU_OFFLOAD_TX_RING_SET_UP_FAILURE;
        break;
      }
	  
	  eth_ipa_to_ring_enable_int( ETH_IPA_TX); 
	  
     
      ipa_eth[index].sm_idx = sm_idx;
      eth_tx_ring_to_buff_sm_init(ipa_eth[index].sm_idx, index);
	  /* Set the pipe number and direction in the Stats */  
      #ifdef UC_ENABLE_DEBUG_LOGGING
	  ipa_eth[index].pDebug = &(gIpaStats.ethStats.tx_ch_stats[sm_idx]);
	  ipa_eth[index].pDebug->ipa_pipe_number = params_ptr.ipa_pipe_number;
      #endif //UC_ENABLE_DEBUG_LOGGING	

      //Get the TAIL pointer of the Tx ring
     ipa_eth[index].tail_ptr_val = ring_getWp(&ipa_eth[index].ETH_ring);

     //Ring a Doorbell to the host. Blocking QMB transfer
      QMB_TransferBlocking(ipa_eth[index].tail_ptr_base_pa,
                         (uint32_t) &(ipa_eth[index].tail_ptr_val),
                         sizeof(uint32_t),
                         QMB_OPERATION_WRITE); 

    }
    else if (params_ptr.dir == ETH_IPA_RX)
    {

      /*--------------------------------------------------------------------------
              Initialize the Rx ETH2gsi  ring sm
             --------------------------------------------------------------------------*/
      if (eth_rx_ring2Ipa_sm_init_ch ( &sm_idx, 
                                       buff_pool_base_pa,
                                       num_buffers,
                                       ipa_eth[index].vir_ch_id,
                                       index) != TRUE)
      {
        response.params.status = IPA_HW_2_CPU_OFFLOAD_RX_RING_SET_UP_FAILURE;
        break;
      }

      eth_ipa_to_ring_enable_int(ETH_IPA_RX);

      ipa_eth[index].sm_idx = sm_idx;

	  /* Set the pipe number and direction in the Stats */  
	  #ifdef UC_ENABLE_DEBUG_LOGGING
	  ipa_eth[index].pDebug = &(gIpaStats.ethStats.rx_ch_stats[sm_idx]);
	  ipa_eth[index].pDebug->ipa_pipe_number = params_ptr.ipa_pipe_number;
	  #endif //UC_ENABLE_DEBUG_LOGGING	  
      /*--------------------------------------------------------------------------
       Advance WP in ring. We use the num buffers in Rx buff pool size to advance the write pointer
       During init A7 update the buff pool PTRs in to Rx ETH Ring
      --------------------------------------------------------------------------*/
     (void)ring_advanceWi(&ipa_eth[index].ETH_ring,num_buffers);
    
      //Get the TAIL pointer of the ring
     ipa_eth[index].tail_ptr_val = ring_getWp(&ipa_eth[index].ETH_ring);

     //Ring a Doorbell to the host. Blocking QMB transfer
      QMB_TransferBlocking(ipa_eth[index].tail_ptr_base_pa,
                         (uint32_t) &(ipa_eth[index].tail_ptr_val),
                         sizeof(uint32_t),
                         QMB_OPERATION_WRITE);   


    }
    else
    {
      assert_ex(0);
    } 
    response.params.status = IPA_HW_2_CPU_OFFLOAD_CMD_STATUS_SUCCESS;
  }while (0);



   /*-------------------------------------------------------------------------- 
      Set the state of the Rx/tx ring to ipa_eth_RING_STATE_RUN_WAIT_GSI      
    --------------------------------------------------------------------------*/
  ipa_eth[index].ring_sm_state = IPA_ETH_RING_STATE_RUN_WAIT_GSI;

  ret_val = ipa_eth[index].pipe_num;
  CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED,
                         response.raw32b, TRUE);

  return ret_val;
}

/*******************************************************************************
  * Function Name : eth_ipa_to_ring_process_gsi_desc
  *
  * Functionality       :  Processes the GSI desc and moves it to ETH ring.
  *                      If RE_cache elements were formed and it is sent to ETH ring
  *                      move to state WAIT_QMB . If not remain in state WAIT_GSI
  *
  * Args                : Index in to the sm_array,
  *
  * Return type         : None
  *
 *********************************************************************************/
void eth_ipa_to_ring_process_gsi_desc(uint8_t index)
{

  void *re_cache=NULL;
  /*----------------------------------------------------------------------------
    Prepare the ETH  ring elements in cache
    Get the number of descriptors closed by IPA
   
    Assumption is that each descriptor closed by IPA needs to be written to a
    TX/Rx ring 
  ----------------------------------------------------------------------------*/
  uint32_t pend_desc = GSI_ChannelGetNumPendingDescriptors(ipa_eth[index].vir_ch_id);

  /*----------------------------------------------------------------------------
    Get number of elements that can be written into the ring.
  ----------------------------------------------------------------------------*/
  uint32_t num_re_to_write = 
         ring_getNumConsecutiveWritableElem(&ipa_eth[index].ETH_ring);

  /*----------------------------------------------------------------------------
    Compute the number of descriptors that can be processed in one shot. 
  ----------------------------------------------------------------------------*/
  uint32_t num_desc = MIN(pend_desc, num_re_to_write);

  uint8_t  re_cache_index = 0;

  GSI_Desc_t* pGsiDesc;


  while(num_desc > 0)
  {
    //Get GSI  desc.
    pGsiDesc = GSI_ChannelGetNextCompletionInfo(ipa_eth[index].vir_ch_id);
	
    //ONLY for Tx direction TBD
    if((pGsiDesc->flags != GSI_DESC_FLAG_EOT))// || (pGsiDesc->flags)       
    {
       ipa_eth[index].recycle_mode = TRUE;      
    }
    /*--------------------------------------------------------------------------
         Copy the buffer pointer into the eth Ring element. 
       --------------------------------------------------------------------------*/
    if  ( ipa_eth[index].direction == ETH_IPA_TX )
    {
      ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].buff_ptr = 
                                    pGsiDesc->ptr ;
      ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].pkt_len = 
                                     (uint16_t)pGsiDesc->size;
      ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].buff_len = 
                                     (uint16_t)pGsiDesc->size;
      ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].own = 
                                       ETH_OWNED;
      ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].ioc = 0;

      ipa_eth[index].ioc_enable++;

	  ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].ctxt= 0;

      if(ipa_eth[index].ioc_enable % 8 == 0)
      {
        ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].ioc = 1;
        ipa_eth[index].ioc_enable = 0;
      }
      if(ipa_eth[index].recycle_mode ==TRUE)
      {
        ipa_eth[index].eth_re_cache.tx_re_cache[re_cache_index].ctxt= 1;
      }        
    } 
    else if  ( ipa_eth[index].direction == ETH_IPA_RX)
    {
      ipa_eth[index].eth_re_cache.rx_re_cache[re_cache_index].buff_ptr = 
                                                                 pGsiDesc->ptr;
      ipa_eth[index].eth_re_cache.rx_re_cache[re_cache_index].own = ETH_OWNED;

    }
    if((pGsiDesc->flags == GSI_DESC_FLAG_EOT) && (ipa_eth[index].recycle_mode == TRUE) )
    {
       ipa_eth[index].recycle_mode = FALSE;
    }
    //Increment the re_cache_index
    re_cache_index++;	
    //Decrement the num_desc to process
    num_desc--;
  }


  if(re_cache_index == 0)
  {
    /*--------------------------------------------------------------------------
      There were no Ring elements that were formed in cache. Move back to
      waiting for GSI interrupt state 
    --------------------------------------------------------------------------*/
    ipa_eth[index].ring_sm_state =  IPA_ETH_RING_STATE_RUN_WAIT_GSI;
	return;
  }  
  
  
  #ifdef UC_ENABLE_DEBUG_LOGGING
  ipa_eth[index].pDebug->num_pkts_processed += re_cache_index;
  #endif //UC_ENABLE_DEBUG_LOGGING
  
  QmbNotifParams_t qmb_param = {ETH_IPA_TO_RING, 
                                index};
  /*--------------------------------------------------------------------------
    We have made Tx/Ring ring elements in the cache. We should initiate a QMB
    transaction
  --------------------------------------------------------------------------*/
  re_cache= &ipa_eth[index].eth_re_cache;
  
  QMB_SendTransfer(ring_getWp(&ipa_eth[index].ETH_ring),
                   (uint32_t)re_cache,
                   (re_cache_index * ETH_IPA_NORMAL_DESC_SZ),
                   QMB_OPERATION_WRITE,
                   qmb_param
                   );
  
  /*--------------------------------------------------------------------------
    Store the number of elements that were written to external mem
    This is needed when the QMB transaction completes. We use this to advance
    the write pointer
  --------------------------------------------------------------------------*/
  ipa_eth[index].eth_re_cache_count = re_cache_index;
  
  /*--------------------------------------------------------------------------
    Move the state machine to WAIT_FOR_QMB
  --------------------------------------------------------------------------*/
  ipa_eth[index].ring_sm_state = IPA_ETH_RING_STATE_RUN_WAIT_QMB;
  
  /*--------------------------------------------------------------------------
      In Tx direction Send a notification to (Tx buff pool to GSI SM )indicating GSI descriptors being available
      In Rx direction Send a notification to (Rx ETH Ring to GSI SM )indicating GSI descriptors being available
  
  --------------------------------------------------------------------------*/
  if ( ETH_IPA_TX                           == ipa_eth[index].direction &&
  	 Tx_BUFF_TO_IPA_STATE_RUN_WAIT_REFILL == eth_tx_buff2Ipa_get_state(ipa_eth[index].sm_idx))
  {
    notif_t newNotif = {ETH_TX_BUFF_TO_IPA, 
                        ETH_GSI_AVAIL,
                      ipa_eth[index].sm_idx,0};
    NOTIF_Push(newNotif, TRUE);
  
  }
  else if ( ETH_IPA_RX                            == ipa_eth[index].direction  &&
  	      ETH_RX_RING_TO_IPA_STATE_RUN_WAIT_GSI == eth_rx_ring2Ipa_get_curr_state(ipa_eth[index].sm_idx))
  {
    notif_t newNotif = {ETH_RX_RING_TO_IPA, 
                        ETH_GSI_AVAIL,
                       ipa_eth[index].sm_idx,0};
    NOTIF_Push(newNotif, TRUE);
  
  }

} //ETH_IPA_TO_RING_sm_process_gsi_desc

/*******************************************************************************
  * Function Name : eth_ipa_to_ring_sm_handle_gsi_int
  *
  * Functionality    :  handles INT from GSI (if in state WAIT_FOR_GSI)
  *                     Else, ignore the INT ( if in state WAIT_QMB)
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
 *********************************************************************************/
void eth_ipa_to_ring_sm_handle_gsi_int(uint8_t index)
{
  if(!ETH_VALIDATE_CH_INDEX(index))
  {
    //for now assert
    assert_ex(0);
  }
  if (ipa_eth[index].ring_sm_state == IPA_ETH_RING_STATE_UNINITIALIZED)
  {
    return ;
  }
  ipa_eth[index].num_gsi_int_handled++;
  #ifdef UC_ENABLE_DEBUG_LOGGING
  eth_ipa_to_eth_ring_logRingState(index);  
  #endif // UC_ENABLE_DEBUG_LOGGING


  /*----------------------------------------------------------------------------
    The GSI interrupt can arrive at any time. Ensure that we are getting this
    interrupt only in valid states  
    However, we should not handle the GSI interupt that comes when we are waiting
    for QMB to finish writing the tx/rx desc ring elements from local to the actual ETH ring
   
    Should the GSI interrupt happen while we are in WAITING_FOR_QMB, ignore the
    notification as we will anyway come into this function after receiving QMB
    completion.
  ----------------------------------------------------------------------------*/
  if(ipa_eth[index].ring_sm_state == IPA_ETH_RING_STATE_RUN_WAIT_GSI)
  {
    ipa_eth[index].num_gsi_int_handled_while_wait_for_gsi++;
    //Process the GSI descriptors
    eth_ipa_to_ring_process_gsi_desc(index);
  }
  else
  {
    ipa_eth[index].num_gsi_int_handled_while_not_in_gsi++; 
    if(!ETH_IPA_TO_RING_SM_IS_RUNNING_STATE(ipa_eth[index].ring_sm_state))
    {
      ipa_eth[index].num_gsi_int_in_non_runnning_state++;
    }	
  }

} //ETH_IPA_TO_RING_sm_handle_gsi_int

/*******************************************************************************
  *
  * Function Name : eth_ipa_to_ring_handle_qmb_completion
  *
  * Functionality    :  Handles QMB completion report
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
 *********************************************************************************/

void eth_ipa_to_ring_handle_qmb_completion(uint8_t index)
{
  if(!ETH_VALIDATE_CH_INDEX(index) ||
     ipa_eth[index].ring_sm_state == IPA_ETH_RING_STATE_RUN_WAIT_GSI)
  {
    //for now assert
    assert_ex(0);
  }
 
  #ifdef UC_ENABLE_DEBUG_LOGGING
  ipa_eth[index].pDebug->num_qmb_int_handled++;
  #endif //UC_ENABLE_DEBUG_LOGGING

  /*----------------------------------------------------------------------------
    Hanle this only if we are in ipa_eth_RING_STATE_RUN_WAIT_QMB state.
  ----------------------------------------------------------------------------*/
  if( ipa_eth[index].ring_sm_state != IPA_ETH_RING_STATE_RUN_WAIT_QMB    )  
  {
    return;
  }

  /*--------------------------------------------------------------------------
    Advance WP in ring. We use the eth_re_cache_count to advance the write pointer
    This field was updated when we programmed QMB to write the Ring element
    to external memory
  --------------------------------------------------------------------------*/
  ring_advanceWi(&ipa_eth[index].ETH_ring, ipa_eth[index].eth_re_cache_count);
  
  //Get the TAIL pointer of the ring
  ipa_eth[index].tail_ptr_val = ring_getWp(&ipa_eth[index].ETH_ring);


  //Ring a Doorbell to the host. Blocking QMB transfer
  QMB_TransferBlocking(ipa_eth[index].tail_ptr_base_pa,
                          (uint32_t) &(ipa_eth[index].tail_ptr_val),
                          sizeof(uint32_t),
                          QMB_OPERATION_WRITE);

  
  /*--------------------------------------------------------------------------
    Reset the eth_re_cache_count to 0
  --------------------------------------------------------------------------*/
  ipa_eth[index].eth_re_cache_count = 0;

  /*--------------------------------------------------------------------------
    Call the function to handle GSI desc (in case we were not able to process
    all descriptors
  --------------------------------------------------------------------------*/
  eth_ipa_to_ring_process_gsi_desc(index);


}

/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_find_sm_intance
  *
  * Functionality    : Finds sm instance using IPA pipe num as distinguisher
  *
  * Args             :  Pipe number : Pipe number associated with the channel
  *                     that needs to be reset / deinitialized
  *
  *
  * Return type      : Uint8_t : the index in to the SM array
 *********************************************************************************/
 
uint8_t eth_ipa_to_ring_find_sm_intance(uint8_t pipe_num)
{
  uint8_t index=0;

  for( index = 0; index < IPA_HW_MAX_ETH_CHANNELS; index++)
  {
    if(ipa_eth[index].pipe_num == pipe_num)
    {
      return index;
    }
  }

  return IPA_HW_MAX_ETH_CHANNELS;
} /* eth_ipa_to_ring_find_sm_intance */

/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_disable_int  
  *
  * Functionality    : Disables interrupts on a given channel. ( interrupts are
  *                    disabled by ETH before ringing DB )
  * Args             : channel direction is used to decide which interrupt register needs
  *                    to be written to 
  *
  * Return type      : None
  *
*********************************************************************************/

static void  eth_ipa_to_ring_disable_int(uint8_t direction)
{

  if ( direction == ETH_IPA_RX )
  {
	 HWIO_OUTMI(IPA_UC_IPA_INT_EN_n,2,ETH_INT_VECTOR,0);
  }
  else if ( direction == ETH_IPA_TX )
  {
	 HWIO_OUTMI(IPA_UC_IPA_INT_EN_n,1,ETH_INT_VECTOR,0);
  }

}

/*******************************************************************************
  *
  * Function Name : eth_ipa_to_ring_sm_deinit_ch
  *
  * Functionality    :  Performs the teardown of a given channel
  *
  * Args             :  Pipe number : Pipe number associated with the channel
  *                     that needs to be reset / deinitialized
  *
  * Return type      : None
 *********************************************************************************/
 
void eth_ipa_to_ring_sm_deinit_ch(uint8_t pipe_num)
{
  IpaHwCpuCmdCompletedResponseData_t response = {{0}};
  uint8_t index =0;

  /*    Initialize the response params   */
  response.params.originalCmdOp = IPA_CPU_2_HW_CMD_OFFLOAD_TEAR_DOWN;

  response.params.status = IPA_HW_2_CPU_OFFLOAD_CMD_STATUS_SUCCESS;

  index = eth_ipa_to_ring_find_sm_intance(pipe_num);

  if(index >= IPA_HW_MAX_ETH_CHANNELS) 
  {
    assert_ex(0);
  }
  
  do
  {
  	 /* Stop and Tear down the channel */
  	/* If stop command fails we need to exit without further clean up. */
    if (GSI_RET_CODE_FAILURE == GSI_Channel_Stop(ipa_eth[index].vir_ch_id) )
    {
  	  response.params.status = (ipa_eth[index].direction == ETH_IPA_RX)?
  							  IPA_HW_CONS_STOP_FAILURE:
  							  IPA_HW_PROD_STOP_FAILURE;
  	  break;	  
    } 
  

    GSI_Channel_Reset(ipa_eth[index].vir_ch_id);

    GSI_Channel_Deinit(ipa_eth[index].vir_ch_id);
	
	//disable eMac Interrupts
	eth_ipa_to_ring_disable_int( ipa_eth[index].direction);
    
    if ( ipa_eth[index].direction == ETH_IPA_TX)
    {
      eth_tx_buff2Ipa_sm_deinit_ch(ipa_eth[index].sm_idx);
      eth_tx_ring_to_buff_sm_deinit_ch(ipa_eth[index].sm_idx);
    }
    else if ( ipa_eth[index].direction == ETH_IPA_RX)
    {
      eth_rx_ring2Ipa_sm_deinit_ch(ipa_eth[index].sm_idx);
    }
    eth_ipa_to_ring_deinit_ch(index);
  }  while(0);
  
	//Write response
	CPU_COMM_WriteResponse((uint8_t)IPA_HW_2_CPU_RESPONSE_CMD_COMPLETED, 
							   response.raw32b, TRUE);
  } /* eth_ipa_to_ring_sm_deinit_ch() */

/*******************************************************************************
  *
  * Function Name    : eth_ipa_to_ring_get_rp
  *
  * Functionality    :  Gets the ring read pointer
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : Uint32_t read pointer
 *********************************************************************************/
uint32_t eth_ipa_to_ring_get_rp ( uint8_t index)
{
  return ring_getRp(&ipa_eth[index].ETH_ring);
}
/*******************************************************************************
  *
  * Function Name : eth_ipa_to_ring_get_NumConsecPendElem
  *
  * Functionality    :  Gets the nunmber of consecutive pending elements 
  *                    (between Ri and Wi) that can be fetched from the 
  *                     ETH ring
  *
  * Args             : Index in to the sm_array,
  * Return type      : num of consecutive pending elements
  *
 *********************************************************************************/
uint8_t eth_ipa_to_ring_get_NumConsecPendElem(uint8_t index)
{
  return (uint8_t)ring_getNumConsecutivePendElem(&ipa_eth[index].ETH_ring);
}

/*******************************************************************************
  *
  * Function Name : eth_ipa_to_ring_advanceRp
  *
  * Functionality    :  Advance Rp
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
*********************************************************************************/
void  eth_ipa_to_ring_advanceRp( uint8_t index , uint8_t count)
{
  ring_advanceRi(&ipa_eth[index].ETH_ring,count);
  
}

/*******************************************************************************
  *
  * Function Name : eth_ipa_to_eth_ring_logRingState
  *
  * Functionality    : Logs ring stats of the ETH ring associated with the channel
  *
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
*********************************************************************************/
void  eth_ipa_to_eth_ring_logRingState( uint8_t index) 
{
  IpaHwRingStats_t *stats_ptr = &(ipa_eth[index].pDebug->ring_stats);
  ring_struct * ring_ptr = &ipa_eth[index].ETH_ring;
  ring_logRingState(ring_ptr, 
  	                ring_getRi(ring_ptr),
                    stats_ptr);
}
#if 0

/*******************************************************************************
  *
  * Function Name :eth_ipa_to_ring_read_stats_reg
  *
  * Functionality    : Reads status register EMAC_DMA_DEBUG_STATUS0 (addr at sts_reg_base_pa)- 
  *                    and writes back the same value in order to reset
  *                    the register contents
  * Args             : Index in to the sm_array,
  *
  * Return type      : None
  *
*********************************************************************************/

void eth_ipa_to_ring_read_stats_reg( uint8_t index)
{

  QMB_TransferBlocking(ipa_eth[index].sts_reg_base_pa,
                          (uint32_t)&Value,
                           sizeof(uint32_t),
                           QMB_OPERATION_READ);

  if ( Value & 4)
  {
    ipa_eth[index].underflow_cnt++; 
  }
  
  if (Value & 1 )
  {
    ipa_eth[index].rx_tx_stop++; 
  }

   /*
   TX Channel status
   3’b000: Stop state - 0
   3’b001: Descriptor fetch state - 0x100 
   3’b010: Wait for status - 0x200 
   3’b011: Reading data from memory - 0x300
   3’b100: Status update - 0x400
   3’b101: Suspended state - 0x500
   3’b110: Closing descriptor - 0x600
   3’b111: Reserved    */

  if ( Value & 0x100 )
  {
    ipa_eth[index].fetch_state++; 
  }

  if ( Value & 0x200 )
  {
    ipa_eth[index].wait_for_status_state++; 
  }
  if ( Value & 0x300 )
  {
    ipa_eth[index].reading_data++; 
  }
  if ( Value & 0x400 )
  {
    ipa_eth[index].status_update++; 
  }
  if ( Value & 0x500 )
  {
    ipa_eth[index].suspend_state++; 
  }
  if ( Value & 0x600 )
  {
    ipa_eth[index].close_desc++; 
  }

  QMB_TransferBlocking(ipa_eth[index].sts_reg_base_pa,
                         (uint32)&Value ,
                         sizeof(uint32_t),
                         QMB_OPERATION_WRITE);

}
#endif

#endif
