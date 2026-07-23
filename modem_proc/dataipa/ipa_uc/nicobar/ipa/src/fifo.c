/*!
  @file
  fifo.c

  @brief
  Implements the fifo module

*/
/*===========================================================================

  Copyright (c) 2017 QUALCOMM Technologies Incorporated. All Rights Reserved

  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  QUALCOMM Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of QUALCOMM Technologies Incorporated.

  $Header: //components/rel/dataipa.mpss/3.2/ipa_uc/nicobar/ipa/src/fifo.c#1 $
==============================================================================*/

#include "fifo.h"

/******************************************************************************
******************************************************************************/
void fifo_init(sfifo *fifo_obj,uint8_t elem_size, uint8_t fifo_size,
              void *base_addr)
{     
  fifo_obj->count = fifo_obj->ri = fifo_obj->wi = 0;
  fifo_obj->element_size = elem_size;
  fifo_obj->fifo_size = fifo_size;
  fifo_obj->fifo_base_addr = base_addr;
}

/******************************************************************************
******************************************************************************/
boolean fifo_push_element(sfifo *fifo_obj, void *new_elem)
{
  uint8_t *curr_ptr,i;
  if( fifo_obj->count == (fifo_obj->fifo_size - 1 )) 
  {
    return FALSE;
  }
   
  curr_ptr = (uint8_t*)fifo_obj->fifo_base_addr + 
   	                  (fifo_obj->element_size * fifo_obj->wi);
 
  for(i=0; i < fifo_obj->element_size;i++)
  {
    *curr_ptr = (*(uint8_t*)new_elem);
    new_elem = (uint8_t*)new_elem + 1;
    curr_ptr++;
  }
  
  fifo_obj->wi = ( fifo_obj->wi+1);

  if(fifo_obj->wi >= fifo_obj->fifo_size)
  {
    fifo_obj->wi = fifo_obj->wi - fifo_obj->fifo_size;
  }
  
  fifo_obj->count++;
  return TRUE;
}


/******************************************************************************
******************************************************************************/
void* fifo_pop_element(sfifo *fifo_obj, boolean peek)
{
  void *res;
  if(0 == fifo_obj->count)
  {
    return NULL;
  }

  res = fifo_obj->fifo_base_addr + 
 	        (fifo_obj->ri) * (fifo_obj->element_size>>2);

  if( !peek )
  {
    fifo_obj->ri = (fifo_obj->ri + 1);

    if(fifo_obj->ri >= fifo_obj->fifo_size)
    {
      fifo_obj->ri = fifo_obj->ri - fifo_obj->fifo_size;
    }
    fifo_obj->count = fifo_obj->count - 1;
  }
  return res;
}
