
#include <string.h>
#include <stdlib.h>
#include "cortex-m3.h"
#include "comdef.h"
#include "ipa_uc_mem_layout.h"
#include "debug.h"
#include "nvic_drv.h"
#include "cpu_comm.h"
#include "notif_mgr.h"
#include "doorbell.h"
#include "ipa.h"
#include "qmb.h"
#include "systick.h"

#ifdef UC_FEATURE_UT
#include "ipa_ucp.h"
#endif /* UC_FEATURE_UT */

#ifdef UC_FEATURE_ZIP
#include "zip_proc.h"
#endif /* UC_FEATURE_ZIP */

typedef void (*ExecFuncPtr)(void) __irq;

extern void GSI_Int_Hdlr(void) __irq;

extern "C"
{
  void __main(void);
}

//Since we use a generic IRQ handler for several IRQs, refer
//to the lower 8 bits of xPSR register to know which IRQ fired. 
//e.g if the lower eight bits has value 15 (0xF) it means 
//systick hdlr fired(register displays execption number in decimal)
PRAGMA_PLACE_CODE_IN_DRAM
void abort_isr(void) __irq
{
   DEBUG_SW_BREAK();
}

//Vector table *must* be placed at 0x0 location in memory
//However it's posible to specify a dummy vector table at 0x0 location and then
//specify the actual vector table location using the Vector Table Offset Register. 
//If placing the vector table at a different location, 
//the alignment must be on a 64-word boundary (0x100 bytes - Refer section "Vector Table Offset Register" in ARM TRM).

static const ExecFuncPtr vector_table[] __attribute__((at(0x0))) =
{
  //system-level Cortex-M3 exceptions come first. The #'s indicates interrupt #s and (#) indicates external interrupt numbering
  (ExecFuncPtr)STACK_START_ADDR,             // Initial stack pointer -  0
  (ExecFuncPtr)__main,                       // Image entry point     -  1  
  abort_isr,                                 // NMI                   -  2 
  HardFault_Handler,                         // Hard fault            -  3  
  abort_isr,                                 // Memory management     -  4  
  abort_isr,                                 // Bus fault             -  5
  abort_isr,                                 // Usage fault           -  6
  0, 0, 0, 0,                                // Reserved              -  7, 8, 9 , 10
  abort_isr,                                 // SVC                   - 11 
  abort_isr,                                 // Debug Monitor         - 12
  0,                                         // Reserved              - 13
  abort_isr,                                 // PendSVC               - 14
  SysTick_Handler,                           // SysTick               - 15

  //External Interrupts
#ifdef UC_FEATURE_MHI
  mbox0Int_Handler,                          // Mbox_Int[0]           - 16 (0)
#else
  abort_isr,                                 // Mbox_Int[0]           - 16 (0)
#endif                                                         
#if defined UC_FEATURE_POWER_COLLAPSE || defined UC_FEATURE_ZIP || defined UC_FEATURE_REG_WRITE_WA || defined UC_FEATURE_RPM_CLK_GATE
  mbox1Int_Handler,                          // Mbox_Int[1]           - 17 (1)
#else
  abort_isr,                                 // Mbox_Int[1]           - 17 (1)
#endif
  abort_isr,                                 // Mbox_Int[2]           - 18 (2)
#ifdef UC_FEATURE_WDI
  mbox3Int_Handler,                          // Mbox_Int[3]           - 19 (3)                                             
#else                                             
  abort_isr,                                 // Mbox_Int[3]           - 19 (3)
#endif
  ipa0Int_Handler,                           // IPA_Int[0]            - 20 (4)
#ifdef UC_FEATURE_UT
  ipa1Int_Handler,                           // IPA_Int[1]            - 21 (5)
#else
  abort_isr,
#endif //UC_FEATURE_UT
  abort_isr,                                 // IPA_Int[2]            - 22 (6)
#ifdef UC_ENABLE_EOT_COAL
  ipa3Int_Handler,                           // IPA_Int[3]            - 23 (7)
#else
  abort_isr,
#endif //UC_ENABLE_EOT_COAL                
  abort_isr,                                 // hwev                  - 24 (8)
#ifdef UC_FEATURE_XLAT
  sw_events_Handler,                         // swev                  - 25 (9)
#else
  abort_isr,                                 
#endif
  qmbReadInt_Handler,                        // qmbRead               - 26 (10)
  qmbWriteInt_Handler,                       // qmbWrite              - 27 (11)

  // Will map to GSI_Int_Hdlr by default. If BAM config is to be used we will 
  // need to dynamically map the correct interrupt handler for bam/gsi.
  //bamNdpInt_Handler,                       // bamNdp                - 28 (12)
  GSI_Int_Hdlr,                              // GSI_Int_Hdlr          - 28 (12)

  SysTickAbs_Handler,            // Timer_Int[0]                       - 29 (13)
#ifdef UC_FEATURE_ZIP_TX_WA
  timer1Int_Handler,            // Timer_Int[1]                       - 30 (14)
#endif /* UC_FEATURE_ZIP_TX_WA */                               
  abort_isr,                    // Timer_Int[2]                       - 31 (15)
#ifdef UC_FEATURE_ZIP
  timer3Int_Handler,            // Timer_Int[3]                       - 32 (16)
#endif //UC_FEATURE_ZIP
};

PRAGMA_PLACE_CODE_IN_DRAM
void EXCEPTIONS_Init(void)
{

  int i, num_ints;

  /*-------------------------------------------------------------- 
                      Configure Interrupts
  ---------------------------------------------------------------*/

  // Disable interrupts globally.
  NVIC_DisableInterrupts();

  // Figure out how many interrupts are supported on this platform.
  num_ints = ((SCS.IntCtrlType & 0x1F) + 1) << 5;

  // Disable all interrupts.
  for(i = 0; i < num_ints / 32; ++i)
    SCS.NVIC.Disable[i] = 0xFFFFFFFF;

  // Clear all interrupts.
  for(i = 0; i < num_ints / 32; ++i)
    SCS.NVIC.Clear[i] = 0xFFFFFFFF;

  NVIC_EnableInterrupts();

  /*-------------------------------------------------------------- 
                      Configure Systick
  ---------------------------------------------------------------*/
  SCS.SysTick.Reload = ((SLOW_CLK_FREQUENCY/1000)-1); //Fires every N+1 clock pulse
  SCS.SysTick.Ctrl = CLKSOURCE_SLOW_CLK|SYSTICK_INT_ENABLE|SYSTICK_COUNTER_ENABLE;

}

PRAGMA_PLACE_CODE_IN_DRAM
void NVIC_EnableIrq(uint8_t irqn)
{
  //SCS.NVIC.Enable[irqn/32] = (1 << (irqn % 32));

  unsigned idx = irqn / 32, mask = (1 << (irqn % 32));

  // Clear the interrupt before enabling it, or the NVIC may store a previously sampled edge.
  SCS.NVIC.Clear[idx]  = mask;
  SCS.NVIC.Enable[idx] = mask;
}

PRAGMA_PLACE_CODE_IN_DRAM
void NVIC_DisableIrq(uint8_t irqn)
{
  SCS.NVIC.Disable[irqn/32] = (1 << (irqn % 32));
}

PRAGMA_PLACE_CODE_IN_DRAM
void NVIC_ClearIrq(uint8_t irqn)
{
  SCS.NVIC.Clear[irqn/32] = (1 << (irqn % 32));
}
