/*!
  @file
  iu_intrinsics.h

  @brief
  IU instruction intrinsics.
*/

/*===========================================================================

  Copyright (c) 2017 Qualcomm Technologies Incorporated. 
  All Rights Reserved
  Qualcomm Proprietary

  Export of this technology or software is regulated by the U.S. Government.
  Diversion contrary to U.S. law prohibited.

  All ideas, data and information contained in or disclosed by
  this document are confidential and proprietary information of
  Qualcomm Technologies Incorporated and all rights therein are expressly reserved.
  By accepting this material the recipient agrees that this material
  and the information contained therein are held in confidence and in
  trust and will not be used, copied, reproduced in whole or in part,
  nor its contents revealed in any manner to others without the express
  written permission of Qualcomm Technologies Incorporated.

===========================================================================*/

#ifndef IU_INTRINSICS_H
#define IU_INTRINSICS_H

// MODEM_FW_NOT_HERCULES: some XXX comments to fix in this file

/*! @brief ALU Instruction Set */
INLINE uint32 IU_R_divustep_RR(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("divustep %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macss_RlRl(int32 Rd, int32 Ra, int32 Rb)
{
  __asm__ ("macss %[Rd], %[Ra].L, %[Rb].L" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macss_RlRh(int32 Rd, int32 Ra, int32 Rb)
{
  __asm__ ("macss %[Rd], %[Ra].L, %[Rb].H" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macss_RhRl(int32 Rd, int32 Ra, int32 Rb)
{
  __asm__ ("macss %[Rd], %[Ra].H, %[Rb].L" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macss_RhRh(int32 Rd, int32 Ra, int32 Rb)
{
  __asm__ ("macss %[Rd], %[Ra].H, %[Rb].H" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macsu_RlRl(int32 Rd, int32 Ra, uint32 Rb)
{
  __asm__ ("macsu %[Rd], %[Ra].L, %[Rb].L" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macsu_RlRh(int32 Rd, int32 Ra, uint32 Rb)
{
  __asm__ ("macsu %[Rd], %[Ra].L, %[Rb].H" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macsu_RhRl(int32 Rd, int32 Ra, uint32 Rb)
{
  __asm__ ("macsu %[Rd], %[Ra].H, %[Rb].L" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_macsu_RhRh(int32 Rd, int32 Ra, uint32 Rb)
{
  __asm__ ("macsu %[Rd], %[Ra].H, %[Rb].H" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_macuu_RlRl(uint32 Rd, uint32 Ra, uint32 Rb)
{
  __asm__ ("macuu %[Rd], %[Ra].L, %[Rb].L" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_macuu_RlRh(uint32 Rd, uint32 Ra, uint32 Rb)
{
  __asm__ ("macuu %[Rd], %[Ra].L, %[Rb].H" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_macuu_RhRl(uint32 Rd, uint32 Ra, uint32 Rb)
{
  __asm__ ("macuu %[Rd], %[Ra].H, %[Rb].L" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_macuu_RhRh(uint32 Rd, uint32 Ra, uint32 Rb)
{
  __asm__ ("macuu %[Rd], %[Ra].H, %[Rb].H" : [Rd]"+r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhss_RlRl(int32 Ra, int32 Rb)
{
  int32 Rd;
  __asm__ ("multhss %[Rd], %[Ra].L, %[Rb].L" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhss_RlRh(int32 Ra, int32 Rb)
{
  int32 Rd;
  __asm__ ("multhss %[Rd], %[Ra].L, %[Rb].H" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhss_RhRl(int32 Ra, int32 Rb)
{
  int32 Rd;
  __asm__ ("multhss %[Rd], %[Ra].H, %[Rb].L" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhss_RhRh(int32 Ra, int32 Rb)
{
  int32 Rd;
  __asm__ ("multhss %[Rd], %[Ra].H, %[Rb].H" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhsu_RlRl(int32 Ra, uint32 Rb)
{
  int32 Rd;
  __asm__ ("multhsu %[Rd], %[Ra].L, %[Rb].L" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhsu_RlRh(int32 Ra, uint32 Rb)
{
  int32 Rd;
  __asm__ ("multhsu %[Rd], %[Ra].L, %[Rb].H" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhsu_RhRl(int32 Ra, uint32 Rb)
{
  int32 Rd;
  __asm__ ("multhsu %[Rd], %[Ra].H, %[Rb].L" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_multhsu_RhRh(int32 Ra, uint32 Rb)
{
  int32 Rd;
  __asm__ ("multhsu %[Rd], %[Ra].H, %[Rb].H" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_multhuu_RlRl(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("multhuu %[Rd], %[Ra].L, %[Rb].L" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_multhuu_RlRh(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("multhuu %[Rd], %[Ra].L, %[Rb].H" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_multhuu_RhRl(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("multhuu %[Rd], %[Ra].H, %[Rb].L" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_multhuu_RhRh(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("multhuu %[Rd], %[Ra].H, %[Rb].H" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}


/*! @brief BITOP Instruction Set */
INLINE int32 IU_R_bclr_RR(int32 Ra, uint32 Rb)
{
  int32 Rd;
  __asm__ ("bclr %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_bcnt_R(uint32 Ra)
{
  uint32 Rd;
  __asm__ ("bcnt %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE uint32 IU_R_bitrev_R(uint32 Ra)
{
  uint32 Rd;
  __asm__ ("bitrev %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE int32 IU_R_bset_RR(int32 Ra, uint32 Rb)
{
  int32 Rd;
  __asm__ ("bset %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_byterev_R(uint32 Ra)
{
  uint32 Rd;
  __asm__ ("byterev %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}


 INLINE uint16 IU_R_SRLI_W(uint32 Ra)
 {
   uint32 Rd;
   __asm__ ("srli %[Rd], %[Ra], 16" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
   return Rd;
 }

INLINE uint32 IU_R_clo_R(int32 Ra)
{
  uint32 Rd;
  __asm__ ("clo %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE uint32 IU_R_clz_R(int32 Ra)
{
  uint32 Rd;
  __asm__ ("clz %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE uint32 IU_R_cto_R(uint32 Ra)
{
  uint32 Rd;
  __asm__ ("cto %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE uint32 IU_R_ctz_R(uint32 Ra)
{
  uint32 Rd;
  __asm__ ("ctz %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE int32 IU_R_exts_RII(int32 Ra, uint32 imm_width, uint32 imm_shift)
{
  int32 Rd;
  __asm__ ("exts %[Rd], %[Ra], %[imm_width], %[imm_shift]" 
           : [Rd]"=r"(Rd) 
           : [Ra]"r"(Ra), [imm_width]"i"(imm_width), [imm_shift]"i"(imm_shift));
  return Rd;
}

INLINE uint32 IU_R_extu_RII(uint32 Ra, uint32 imm_width, uint32 imm_shift)
{
  uint32 Rd;
  __asm__ ("extu %[Rd], %[Ra], %[imm_width], %[imm_shift]" 
           : [Rd]"=r"(Rd) 
           : [Ra]"r"(Ra), [imm_width]"i"(imm_width), [imm_shift]"i"(imm_shift));
  return Rd;
}

INLINE uint32 IU_R_insb_RII(uint32 Rd, uint32 Ra, uint32 imm_width, uint32 imm_shift)
{
  __asm__ ("insb %[Rd], %[Ra], %[imm_width], %[imm_shift]" 
           : [Rd]"+r"(Rd) 
           : [Ra]"r"(Ra), [imm_width]"i"(imm_width), [imm_shift]"i"(imm_shift));
  return Rd;
}


/*! @brief COMP Instruction Set */
INLINE uint32 IU_R_seq_RR(int32 Ra, int32 Rb)
{
  uint32 Rd;
  __asm__ ("seq %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_seqi_RI(int32 Ra, int16 SIMM11)
{
  uint32 Rd;
  __asm__ ("seqi %[Rd], %[Ra], %[SIMM11]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [SIMM11]"i"(SIMM11));
  return Rd;
}

INLINE uint32 IU_R_sequ_RR(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("sequ %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_sequi_RI(uint32 Ra, uint16 UIMM11)
{
  uint32 Rd;
  __asm__ ("sequi %[Rd], %[Ra], %[UIMM11]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [UIMM11]"i"(UIMM11));
  return Rd;
}

INLINE uint32 IU_R_sge_RR(int32 Ra, int32 Rb)
{
  uint32 Rd;
  __asm__ ("sge %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_sle_RR(int32 Ra, int32 Rb)
{
  uint32 Rd;
  __asm__ ("sle %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_slt_RR(int32 Ra, int32 Rb)
{
  uint32 Rd;
  __asm__ ("slt %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

/*! @brief CPRIF Instruction Set */
INLINE uint32 IU_R_mfcp_R(uint32 Ra)
{
  uint32 Rd;
  __asm__ volatile ("mfcp %[Rd], %[Ra]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra));
  return Rd;
}

INLINE void IU_mtcp_RR(uint32 Rc, uint32 Ra)
{
  __asm__ volatile ("mtcp %[Rc], %[Ra]" : : [Rc]"r"(Rc), [Ra]"r"(Ra));
} 

/* Write 16/32 bit immediate to CPRIF address Ra */
INLINE void IU_mtcpi_IR(uint32 val, uint32 Ra)
{
  __asm__ volatile ("mtcpi %[val], %[Ra]" : : [val]"i"(val), [Ra]"r"(Ra));
} 

/* Write 16 bit immediate to upper halfword of CPRIF address Ra */
INLINE void IU_mtcphi_IR(uint16 val, uint32 Ra)
{
  __asm__ volatile ("mtcphi %[val], %[Ra]" : : [val]"i"(val), [Ra]"r"(Ra));
} 

/* Write register to CPRIF immediate address */
INLINE void IU_mtcpai_RI(uint32 Rc, uint16 addr)
{
  __asm__ volatile ("mtcpai %[Rc], %[addr]" : : [Rc]"r"(Rc), [addr]"i"(addr));
} 

/*! @brief IDLE Instruction Set */
INLINE void IU_wait(void)
{
  __asm__ volatile ("wait" : : );
} 


/*! @brief IRQ Instruction Set */
/* Interrupt enable/disable. Non-register forms are not included, since those are unsafe for nested code. */

INLINE void IU_eir_R(uint32 Ra)
{
  __asm__ volatile ("ei %[Ra]" : : [Ra]"r"(Ra));
}

INLINE uint32 IU_R_dir(void) 
{
  uint32 Rd;
  __asm__ volatile ("di %[Rd]" : [Rd]"=r"(Rd));
  return Rd;
}

INLINE void IU_setint_R(uint32 Ra)
{
  __asm__ volatile ("setint %[Ra]" : : [Ra]"r"(Ra));
}

INLINE void IU_clrint_R(uint32 Ra)
{
  __asm__ volatile ("clrint %[Ra]" : : [Ra]"r"(Ra));
}


/*! @brief MEM Instruction Set */
INLINE void IU_memset(uint32 Rc, uint8 LEN4, uint32 Ra)
{
  __asm__ volatile ("memset %[Rc], %[LEN4], %[Ra]" : : [Rc]"r"(Rc), [LEN4]"i"(LEN4), [Ra]"r"(Ra) : "memory");
}


/*! @brief MOVE Instruction Set */
INLINE uint32 IU_R_movhi_RI(uint32 Rd, uint16 UIMM16)
{
  __asm__ ("movhi %[Rd], %[UIMM16]" : [Rd]"+r"(Rd) : [UIMM16]"i"(UIMM16));
  return Rd;
}

INLINE uint32 IU_R_movli_RI(uint32 Rd, uint16 UIMM16)
{
  __asm__ ("movli %[Rd], %[UIMM16]" : [Rd]"+r"(Rd) : [UIMM16]"i"(UIMM16));
  return Rd;
}

INLINE uint32 IU_R_movshfi_RI(uint16 UIMM16)
{
  uint32 Rd;
  __asm__ ("movshfi %[Rd], %[UIMM16]" : [Rd]"=r"(Rd) : [UIMM16]"i"(UIMM16));
  return Rd;
}


/*! @brief SELECT Instruction Set */
INLINE int32 IU_R_max_RR(int32 Ra, int32 Rb)
{
  int32 Rd;
  __asm__ ("max %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_maxu_RR(uint32 Ra, uint32 Rb)
{
  uint32 Rd;
  __asm__ ("maxu %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE int32 IU_R_min_RR(int32 Ra,int32 Rb)
{
  int32 Rd;
  __asm__ ("min %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

INLINE uint32 IU_R_minu_RR(uint32 Ra,uint32 Rb)
{
  uint32 Rd;
  __asm__ ("minu %[Rd], %[Ra], %[Rb]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [Rb]"r"(Rb));
  return Rd;
}

#if 1
// XXX Compiler doesn't accept immediate operand, workaround for now.

#define IU_R_maxi_RI(Ra, SIMM11) IU_R_max_RR(Ra,(int32)SIMM11)
#define IU_R_mini_RI(Ra, SIMM11) IU_R_min_RR(Ra,(int32)SIMM11)

#else
INLINE int32 IU_R_maxi_RI(int32 Ra, int16 SIMM11)
{
  int32 Rd;
  __asm__ ("maxi %[Rd], %[Ra], %[SIMM11]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [SIMM11]"i"(SIMM11));
  return Rd;
}

INLINE int32 IU_R_mini_RI(int32 Ra,int16 SIMM11)
{
  int32 Rd;
  __asm__ ("min %[Rd], %[Ra], %[SIMM11]" : [Rd]"=r"(Rd) : [Ra]"r"(Ra), [SIMM11]"i"(SIMM11));
  return Rd;
}
#endif // XXX: end of workaround


/*! @brief SPR Instruction Set */
#if 0
// XXX Compiler doesn't accept immediate operand, workaround for now.

#define IU_R_movfs_S(spr) _IU_R_movfs_S(spr)

#define _IU_R_movfs_S(spr) ({ \
  uint32 Rd; \
  __asm__ volatile ("movfs %[Rd], S" #spr : [Rd]"=r"(Rd)); \
  Rd; \
})

#define IU_movts_SR(spr,_Ra) _IU_movts_SR(spr,_Ra)

#define _IU_movts_SR(spr,_Ra) \
  __asm__ volatile ("movts S" #spr ", %[Ra]" : : [Ra]"r"(_Ra))


#else
INLINE uint32 IU_R_movfs_S(uint32 spr)
{
  uint32 Rd;
  __asm__ volatile ("movfs %[Rd], S%[spr]" : [Rd]"=r"(Rd) : [spr]"i"(spr));
  return Rd;
}

INLINE void IU_movts_SR(uint32 spr, uint32 Ra)
{
  __asm__ volatile ("movts S%[spr], %[Ra]" : : [spr]"i"(spr), [Ra]"r"(Ra));
}
#endif


/*! @brief SYNC Instruction Set */
INLINE void IU_delay(uint8 UIMM8)
{
  __asm__ volatile ("delay %[UIMM8]" : : [UIMM8]"i"(UIMM8));
} 

INLINE void IU_nop(void)
{
  __asm__ volatile ("nop" : : );
} 

INLINE void IU_sync(uint8 UIMM4)
{
  __asm__ volatile ("sync %[UIMM4]" : : [UIMM4]"i"(UIMM4));
}

INLINE void IU_synca(void)
{
  __asm__ volatile ("synca" : : );
} 

INLINE void IU_syncr(uint8 UIMM4)
{
  __asm__ volatile ("syncr %[UIMM4]" : : [UIMM4]"i"(UIMM4));
}

INLINE void IU_syncwf(uint8 UIMM4)
{
  __asm__ volatile ("syncwf %[UIMM4]" : : [UIMM4]"i"(UIMM4));
}

INLINE void IU_syncwl(uint8 UIMM4)
{
  __asm__ volatile ("syncwl %[UIMM4]" : : [UIMM4]"i"(UIMM4));
}


/*! @brief TRAP Instruction Set */
INLINE void IU_trap(uint8 UIMM4)
{
  __asm__ volatile ("trap %[UIMM4]" : : [UIMM4]"i"(UIMM4));
}


/* Pseudo-instructions for sim, HW treats as no-op */

// Print a string
INLINE void IU_p_puts(const char *str)
{
  __asm__ volatile ("p_puts %[str]" : : [str]"r"(str));
}

// Print a register (in decimal)
INLINE void IU_p_preg(int32 reg)
{
  __asm__ volatile ("p_preg %[reg]" : : [reg]"r"(reg));
}

// Dump all registers
INLINE void IU_p_pregs(void)
{
  __asm__ volatile ("p_pregs");
}

// Print a character
INLINE void IU_p_outc(char c)
{
  __asm__ volatile ("p_outc %[reg]" : : [reg]"r"(c));
}

// Return the current processor cycle count
INLINE uint32 IU_p_cycle(void)
{
  uint32 cycle;
  __asm__ volatile ("p_cycle %[cycle]" : [cycle]"=r"(cycle));
  return cycle;
}

// Halt the sim with an error
INLINE void IU_p_hlt(void)
{
  __asm__ volatile ("p_hlt");
}

// Exit sim cleanly with a return code
INLINE void IU_p_exit(int status) 
{
  __asm__ volatile ("p_exit %[status]" : : [status]"r"(status));
}

// Generate a syscall index
INLINE void IU_p_syscalli(int imm) 
{
  __asm__ volatile ("p_syscalli %[imm]" : : [imm]"i"(imm));
}

#endif // IU_INTRINSICS_H
