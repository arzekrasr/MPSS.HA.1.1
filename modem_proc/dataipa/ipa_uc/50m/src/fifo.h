/*=========================================================================*//**
    @file  fifo.h

    @brief Declares the fifo class
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2013 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/

#ifndef FIFO_H_
#define FIFO_H_

#include "global_defs.h"

/**
 * @class   sfifo
 *
 * @brief   Simplify fifo optimized for code size under the constraints: DEPTH must be relatively small (up to 8 bits). 
*/
template <typename TYPE,int DEPTH>
class sfifo {
public:

   inline void init(void)
   {
	   assert_ex(DEPTH < 256) ;       
	   count = rp = wp = 0;
   }

   /**
    * @brief   Pushes an object into the head of fifo. 
    *
    * @param   newVar   The element to push. 
    *
    * @return  0 for success, otherwise for failure. 
   */
   inline int push(const TYPE &newVar)
   {
      if (count == DEPTH)
      {
          return -1;
      }
      array[wp] = newVar;

      wp = (wp + 1) % DEPTH;
      count++;

	  return 0;
	}

   /**
    * @brief   peek the oldest object in fifo. 
    *
    * @return  NULL in case fifo is empty, otherwise return pointer for the oldest element in fifo. 
   */
   inline TYPE* peek()
   {
      if (0 == count)
      {
         return NULL;
      }

      return &array[rp];
	}

  /**
    * @brief   Pop out the oldest object in fifo. 
    *
    * @return  NULL in case fifo is empty, otherwise return pointer for the oldest element in fifo and pop it out. 
   */
   inline TYPE* pop()
   {
      TYPE* res;

      if (0 == count)
      {
         return NULL;
      }

      res = &array[rp];

      rp = (rp + 1) % DEPTH;
      count--;

      return res;
	}

private:
   TYPE array[DEPTH];
   uint8_t rp;	      /**< The read pointer */
   uint8_t wp; 	   /**< The write pointer */
   uint8_t count; 	/**< Number of elemnts in fifo */
};

#endif /* FIFO_H_ */
