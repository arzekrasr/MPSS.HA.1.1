/*=========================================================================*//**
    @file  zip_proc.h

    @brief Processing related to the ZIP State Machine
*//****************************************************************************/
/*------------------------------------------------------------------------------
    Copyright (c) 2014 Qualcomm Technologies Incorporated.
    All Rights Reserved.
    Qualcomm Confidential and Proprietary
------------------------------------------------------------------------------*/


#ifndef ZIP_PROC_H
#define ZIP_PROC_H

#include "ipa_hw_interface_i.h"
#include "ipa_hw_interface_zip.h"

#ifdef UC_FEATURE_ZIP
/*------------------------------------------------------------------------------
                               Macro Definitions
------------------------------------------------------------------------------*/
#define ZIP_INIT_MBOX_IDX  (IPA_HW_ZIP_INIT_MBOX_n % 16)
#define ZIP_HPQ_MBOX_IDX   (IPA_HW_ZIP_HPQ_MBOX_n  % 16)
#define ZIP_LPQ_MBOX_IDX   (IPA_HW_ZIP_LPQ_MBOX_n  % 16)

#define ZIP_FIRST_Q_MBOX_IDX ZIP_HPQ_MBOX_IDX

#define ZIP_MAILBOX_MASK    ((1 << ZIP_INIT_MBOX_IDX) | (1 << ZIP_HPQ_MBOX_IDX) | (1 << ZIP_LPQ_MBOX_IDX))
#define ZIP_MAILBOX_Q_MASK  ((1 << ZIP_HPQ_MBOX_IDX) | (1 << ZIP_LPQ_MBOX_IDX)) //Mask pointing to Q mboxes 20 and 21

#define QDSS_DOORBELL_IRQ                 (1 << 18)
#define QDSS_REQ_PROG_TO_CMDQ             (1 << 19)
#define QDSS_SECTOR_DMAW_START            (1 << 20)
#define QDSS_ZIP_TX_COMPLETE              (1 << 21)

#define QDSS_SECTOR_READY_CHECK_START     (1 << 23)
#define QDSS_SECTOR_DMAW_PROGRAMMED       (1 << 24)
#define QDSS_SECTOR_DMAW_COMPLETED        (1 << 25)
#define QDSS_SECTOR_DMAW_BURST_TRIGGER    (1 << 26)

#define QDSS_SECTOR_POP_COMPLETED         (1 << 29)
#define QDSS_SECTOR_DMAW_BURST_TRIGGER_START    (1 << 30)


/**< Bitmask representation for pipes that are statically declared  as producers - 0, 2, 5, 8, 9, 10 */
#define PIPE0_BMASK      0x1 // Pipe 0 corresponds to index 0 in NumRedBelow[] and NumYellowAbove[] Stats array
#define PIPE2_BMASK      0x2 // Pipe 2 corresponds to index 1
#define PIPE5_BMASK      0x4 // Pipe 5 corresponds to index 2
#define PIPE8_BMASK      0x8 // Pipe 8 corresponds to index 3
#define PIPE9_BMASK      0x10 // Pipe 9 corresponds to index 4
#define PIPE10_BMASK     0x20 // Pipe 10 corresponds to index 5

/**
 * @brief   Maximal ID of a Packet Context (there is 16 Packet Contexts [0:15] )
*/
#define IPA_MAX_PACKET_CONTEXT_ID               15

/**
 * @brief   Size of a Packet Context.
*/
#define IPA_PACKET_CONTEXT_SIZE_IN_BYTES        0x80


/**
 * @brief   Structure of IPv4 Packet CONTEXT
*/
typedef PACK(struct)
{
   /* dword 0	Global                  ================================= IPv4 */
   PACK(struct)
   {
      uint32 opcode                 :  8;
      uint32 state                  :  8;
      uint32 exc_deagg              :  1;
      uint32 exc_pkt_version        :  1;
      uint32 exc_pkt_len            :  1;
      uint32 exc_threshold          :  1;
      uint32 exc_sw                 :  1;
      uint32 exc_nat                :  1;
      uint32 exc_frag_miss          :  1;
      uint32 reserved_23            :  1;
      uint32 exceptions_res         :  8;
      uint32 reserved_32_33         :  2;
      uint32 pkt_2nd_pass           :  1;
      uint32 xlat_bypass            :  1;
      uint32 dcph_valid             :  1;
      uint32 ucp_on                 :  1;
      uint32 security_flush         :  1;
      uint32 replication            :  1;
      uint32 src_stts_en            :  1;
      uint32 dest_stts_en           :  1;
      uint32 frag_stts_en           :  1;
      uint32 eot_dest               :  1;
      uint32 eot_notif              :  1;
      uint32 aggr_bypass            :  1;
      uint32 prev_eot_dest          :  1;
      uint32 prev_eot_notif         :  1;
      uint32 rx_flags               :  8;
      uint32 data_cmdq_ptr          :  8;
   } global;

   /* dword 1	Sectors                 ================================= IPv4 */
   PACK(struct)
   {
      uint32 sec_header             :  5;
      uint32 sec_data               :  7;
      uint32 sec_hdri1              :  6;
      uint32 sec_hdri2              :  6;
      uint32 sec_dcmp               :  7;
      uint32 reserved_31            :  1;
      uint32 reserved_32_34         :  3;
      uint32 notif_pipe             :  5;
      uint32 src_id                 :  8;
      uint32 reserved_48            :  1;
      uint32 src_pipe               :  5;
      uint32 dest_pipe              :  5;
      uint32 frag_pipe              :  5;
   } sectors;

   /* dword 2	Length                  ================================= IPv4 */
   PACK(struct)
   {
      uint32 rx_packet_length       : 16;
      uint32 revised_packet_length  : 16;
      uint32 dmar_valid_length      : 16;
      uint32 dcph_valid_length      : 16;
   } length;

   /* dword 3	Header+HDRI+FRAG        ================================= IPv4 */
   PACK(struct)
   {
      uint32 src_hdr_len            :  8;
      uint32 ip_payload_offset      :  9;
      uint32 reserved_17_22         :  6;
      uint32 frag_rule              :  4;
      uint32 frag_table             :  1;
      uint32 frag_hit               :  1;
      uint32 frag_en                :  1;
      uint32 frag_bypass            :  1;
      uint32 frag_process           :  1;
      uint32 frag_hdr_offset        :  9;
      uint32 hdri_result            :  6;
      uint32 hdri_result_valid      :  1;
      uint32 hdri_bypass            :  1;
      uint32 hdr_l                  :  1;
      uint32 header_offset          : 10;
      uint32 metadata_valid         :  1;
      uint32 metadata_type          :  2;
      uint32 reserved_63            :  1;
   } header_hdri_frag;

   /* dword 4	TAG                     ================================= IPv4 */
   PACK(struct)
   {
      uint32 tag_info_0_31          : 32;																																															
      uint32 tag_info_32_47         : 16;																																															
      uint32 reserved_48_63         : 16;
   } tag;

   /* dword 5	metadata + decomp       ================================= IPv4 */
   PACK(struct)
   {
      uint32 metadata               : 32;
      uint32 decomp_result          :  6;
      uint32 decomp_result_valid    :  1;
      uint32 decomp_bypass          :  1;
      uint32 dcmp_proc_cycles       : 24;
   } metadata_decomp;

   /* dword 6	IP Header               ================================= IPv4 */
   PACK(struct)
   {
      uint32 ihl_offset             :  8;
      uint32 protocol               :  8;
      uint32 tos                    :  8;
      uint32 id_0_7                 :  8;    /* the field "id" must be separated on 2 parts */
      uint32 id_8_15                :  8;    /* id = (id_8_15 << 8) | id_0_7 */
      uint32 v6_reserved            :  4;
      uint32 reserved_44_47         :  4;   
      uint32 ff                     :  1;		/* first fragment */
      uint32 mf                     :  1;		/* more frags bit */
      uint32 pkt_is_frag            :  1;
      uint32 tcp_ctrl               :  5;
      uint32 stream_id              :  8;
   } ip_header;

   /* dword 7	Filter + Router         ================================= IPv4 */
   PACK(struct)
   {
      uint32 filter_result          :  6;
      uint32 filter_result_valid    :  1;
      uint32 filter_bypass          :  1;
      uint32 fr_l                   :  1;		/* Locality in Filter rule: L=1 -> Local RAM, L=0 -> System Memory */
      uint32 fl_h                   :  1;		/* Header retantion can be from: Filter, Router */
      uint32 fr_g                   :  1;		/* Globality of the pipe rules: G=1 -> Rule is in SNOC, G=0 -> Rule is in RAM */
      uint32 fr_ret                 :  1;
      uint32 fr_rule_id             : 10;
      uint32 reserved_22_31         : 10;   
      uint32 router_result          :  6;
      uint32 router_result_valid    :  1;
      uint32 router_bypass          :  1;
      uint32 rt_l                   :  1;		/* Locality in Route rule: L=1 -> Local RAM, L=0 -> System Memory */
      uint32 rt_h                   :  1;
      uint32 rt_table_index         :  5;
      uint32 rt_match               :  1;
      uint32 rt_rule_id             : 10;
      uint32 reserved_58_59         :  2;   
      uint32 vol_ic_dcph_cfg        :  1;
      uint32 vol_ic_tag_stts        :  1;
      uint32 vol_ic_pkt_init_ex     :  1;
      uint32 vol_ic_pkt_init        :  1;
   } fnr;

   /* dword 8	UCP                     ================================= IPv4 */
   PACK(struct)
   {
      uint32 reserved_0_6           :  7;
      uint32 ul_cs_start_diff       :  9;
      uint32 ucp_cmd_id             : 16;
      uint32 ucp_cmd_params         : 32;
   } ucp;

   /* dword 9	NAT + frag + tx         ================================= IPv4 */
   PACK(struct)
   {
      uint32 nat_result             :  6;
      uint32 nat_result_valid       :  1;
      uint32 nat_bypass             :  1;
      uint32 nat_table_index        : 13;
      uint32 nat_type               :  2;		/* src 1 ,dest  2, bypass 0 */
      uint32 reserved_23_28         :  6;
      uint32 tx_pkt_suspended       :  1;
      uint32 tx_pkt_dropped         :  1;
      uint32 tx_pkt_transferred     :  1;
      uint32 tx_holb_counter        : 32;
   } nat_frag_tx;

   /* dword 10	DCPH                    ================================= IPv4 */
   PACK(struct)
   {
      uint32 dcph_result            :  6;
      uint32 dcph_result_valid      :  1;
      uint32 dcph_bypass            :  1;
      uint32 reserved_8_15          :  8;
      uint32 dcph_cfg_size          : 16;
      uint32 dcph_cfg_count         : 32;
   } dcph;

   /* dword 11	Trans sequence 1 + CS   ================================= IPv4 */
   PACK(struct)
   {
      uint32 trnseq_0                        :  3;
      uint32 trnseq_1                        :  3;
      uint32 trnseq_2                        :  3;
      uint32 trnseq_3                        :  3;
      uint32 trnseq_4                        :  3;
      uint32 cs_disable_trailer_valid_bit    :  1;
      uint32 dest_hdr_len                    :  8;
      uint32 reserved_24                     :  1;
      uint32 tx_holb_timer_overflow          :  1;
      uint32 tx_holb_timer_running           :  1;
      uint32 cs_required                     :  1;
      uint32 dps_tx_pop_cnt                  :  2;
      uint32 dps_tx_push_cnt                 :  2;
      uint32 reserved_32_35                  :  4;
      uint32 dcmp_dps_tx_cmd_inc             :  4;
      uint32 trnseq_ex_length                :  8;
      uint32 trnseq_4_length                 :  8;
      uint32 trnseq_4_offset                 :  8;
   } trnseq1_cs;

   /* dword 12	Trans sequence 2        ================================= IPv4 */
   PACK(struct)
   {
      uint32 trnseq_0_length        :  8;
      uint32 trnseq_0_offset        :  8;
      uint32 trnseq_1_length        :  8;
      uint32 trnseq_1_offset        :  8;
      uint32 trnseq_2_length        :  8;
      uint32 trnseq_2_offset        :  8;
      uint32 trnseq_3_length        :  8;
      uint32 trnseq_3_offset        :  8;
   } trnseq2;

   /* dword 13	FRAG rule - NAT         ================================= IPv4 */
   PACK(struct)
   {
      uint32 nat_ip_address         : 32;
      uint32 nat_ip_cs_diff         : 16;
      uint32 frag_dest_pipe         :  5;
      uint32 frag_nat_type          :  2;		/* src 1 ,dest  2, bypass 0 */
      uint32 frag_fr_ret            :  1;
      uint32 frag_protocol          :  8;
   } frag_rule_nat;

   /* dword 14	FRAG rule - IP          ================================= IPv4 */
   PACK(struct)
   {
      uint32 src_ip_address         : 32;
      uint32 dest_ip_address        : 32;
   } frag_rule_ip;

   /* dword 15	Reserved                ================================= IPv4 */
   PACK(struct)
   {
      uint32 reserved_0_31          : 32;   
      uint32 reserved_32_36         :  5;   
      uint32 frag_hdr_l             :  1;		/* 	Header locality field of Route Output (mentioned as S at few places) : L=0 -> Local RAM, L=1 -> System Memory
                                             Notice the polarity is opposite to FR_L/RT_L 
                                             */
      uint32 frag_header_offset     : 10;
      uint32 frag_id                : 16;
   } reserved;
}
ipa_Ipv4PacketContext;

/**
 * @brief   Structure of IPv6 Packet CONTEXT
*/
typedef PACK(struct)
{
   /* dword 0	Global                  ================================= IPv6 */
   PACK(struct)
   {
      uint32 opcode                 :  8;
      uint32 state                  :  8;
      uint32 exc_deagg              :  1;
      uint32 exc_pkt_version        :  1;
      uint32 exc_pkt_len            :  1;
      uint32 exc_threshold          :  1;
      uint32 exc_sw                 :  1;
      uint32 exc_nat                :  1;
      uint32 exc_frag_miss          :  1;
      uint32 reserved_23            :  1;                                    
      uint32 exceptions_res         :  8;
      uint32 reserved_32_33         :  2;
      uint32 pkt_2nd_pass           :  1;
      uint32 xlat_bypass            :  1;
      uint32 dcph_valid             :  1;
      uint32 ucp_on                 :  1;
      uint32 security_flush         :  1;
      uint32 replication            :  1;
      uint32 src_stts_en            :  1;
      uint32 dest_stts_en           :  1;
      uint32 frag_stts_en           :  1;
      uint32 eot_dest               :  1;
      uint32 eot_notif              :  1;
      uint32 aggr_bypass            :  1;
      uint32 prev_eot_dest          :  1;
      uint32 prev_eot_notif         :  1;
      uint32 rx_flags               :  8;
      uint32 data_cmdq_ptr          :  8;
   } global;

   /* dword 1	Sectors                 ================================= IPv6 */
   PACK(struct)
   {
      uint32 sec_header             :  5;
      uint32 sec_data               :  7;
      uint32 sec_hdri1              :  6;
      uint32 sec_hdri2              :  6;
      uint32 sec_dcmp               :  7;
      uint32 reserved_31            :  1;
      uint32 reserved_32_34         :  3;
      uint32 notif_pipe             :  5;
      uint32 src_id                 :  8;
      uint32 reserved_48            :  1;
      uint32 src_pipe               :  5;
      uint32 dest_pipe              :  5;
      uint32 frag_pipe              :  5;
   } sectors;

   /* dword 2	Length                  ================================= IPv6 */
   PACK(struct)
   {
      uint32 rx_packet_length       : 16;
      uint32 revised_packet_length  : 16;
      uint32 dmar_valid_length      : 16;
      uint32 dcph_valid_length      : 16;
   } length;

   /* dword 3	Header+HDRI+FRAG        ================================= IPv6 */
   PACK(struct)
   {
      uint32 src_hdr_len            :  8;
      uint32 ip_payload_offset      :  9;
      uint32 reserved_17_22         :  6;
      uint32 frag_rule              :  4;
      uint32 frag_table             :  1;
      uint32 frag_hit               :  1;
      uint32 frag_en                :  1;
      uint32 frag_bypass            :  1;
      uint32 frag_process           :  1;
      uint32 frag_hdr_offset        :  9;
      uint32 hdri_result            :  6;
      uint32 hdri_result_valid      :  1;
      uint32 hdri_bypass            :  1;
      uint32 hdr_l                  :  1;
      uint32 header_offset          : 10;
      uint32 metadata_valid         :  1;
      uint32 metadata_type          :  2;
      uint32 reserved_63            :  1;
   } header_hdri_frag;

   /* dword 4	TAG                     ================================= IPv6 */
   PACK(struct)
   {
      uint32 tag_info_0_31          : 32;																																															
      uint32 tag_info_32_47         : 16;																																															
      uint32 reserved_48_63         : 16;
   } tag;

   /* dword 5	metadata + decomp       ================================= IPv6 */
   PACK(struct)
   {
      uint32 metadata               : 32;
      uint32 decomp_result          :  6;
      uint32 decomp_result_valid    :  1;
      uint32 decomp_bypass          :  1;
      uint32 dcmp_proc_cycles       : 24;
   } metadata_decomp;

   /* dword 6	IP Header               ================================= IPv6 */
   PACK(struct)
   {
      uint32 ihl_offset             :  8;
      uint32 protocol               :  8;
      uint32 tc                     :  8;    
      uint32 fl_0_7                 :  8;    /* the field "fl" must be separated on 2 parts */
      uint32 fl_8_19                : 12;    /* fl = (fl_8_19 << 8) | fl_0_7 */
      uint32 reserved_44_47         :  4;   
      uint32 ff                     :  1;		/* first fragment */
      uint32 mf                     :  1;		/* more frags bit */
      uint32 pkt_is_frag            :  1;
      uint32 tcp_ctrl               :  5;
      uint32 stream_id              :  8;
   } ip_header;

   /* dword 7	Filter + Router         ================================= IPv6 */
   PACK(struct)
   {
      uint32 filter_result          :  6;
      uint32 filter_result_valid    :  1;
      uint32 filter_bypass          :  1;
      uint32 fr_l                   :  1;		/* Locality in Filter rule: L=1 -> Local RAM, L=0 -> System Memory */
      uint32 fl_h                   :  1;		/* Header retantion can be from: Filter, Router */
      uint32 fr_g                   :  1;		/* Globality of the pipe rules: G=1 -> Rule is in SNOC, G=0 -> Rule is in RAM */
      uint32 fr_ret                 :  1;
      uint32 fr_rule_id             : 10;
      uint32 reserved_22_31         : 10;   
      uint32 router_result          :  6;
      uint32 router_result_valid    :  1;
      uint32 router_bypass          :  1;
      uint32 rt_l                   :  1;		/* Locality in Route rule: L=1 -> Local RAM, L=0 -> System Memory */
      uint32 rt_h                   :  1;
      uint32 rt_table_index         :  5;
      uint32 rt_match               :  1;
      uint32 rt_rule_id             : 10;
      uint32 reserved_58_59         :  2;   
      uint32 vol_ic_dcph_cfg        :  1;
      uint32 vol_ic_tag_stts        :  1;
      uint32 vol_ic_pkt_init_ex     :  1;
      uint32 vol_ic_pkt_init        :  1;
   } fnr;

   /* dword 8	UCP                     ================================= IPv6 */
   PACK(struct)
   {
      uint32 reserved_0_6           :  7;
      uint32 ul_cs_start_diff       :  9;
      uint32 ucp_cmd_id             : 16;
      uint32 ucp_cmd_params         : 32;
   } ucp;

   /* dword 9	NAT + frag + tx         ================================= IPv6 */
   PACK(struct)
   {
      uint32 nat_result             :  6;
      uint32 nat_result_valid       :  1;
      uint32 nat_bypass             :  1;
      uint32 nat_table_index        : 13;
      uint32 nat_type               :  2;		/* src 1 ,dest  2, bypass 0 */
      uint32 reserved_23_28         :  6;
      uint32 tx_pkt_suspended       :  1;
      uint32 tx_pkt_dropped         :  1;
      uint32 tx_pkt_transferred     :  1;
      uint32 tx_holb_counter        : 32;
   } nat_frag_tx;

   /* dword 10	DCPH                    ================================= IPv6 */
   PACK(struct)
   {
      uint32 dcph_result            :  6;
      uint32 dcph_result_valid      :  1;
      uint32 dcph_bypass            :  1;
      uint32 reserved_8_15          :  8;
      uint32 dcph_cfg_size          : 16;
      uint32 dcph_cfg_count         : 32;
   } dcph;

   /* dword 11	Trans sequence 1 + CS   ================================= IPv6 */
   PACK(struct)
   {
      uint32 trnseq_0                        :  3;
      uint32 trnseq_1                        :  3;
      uint32 trnseq_2                        :  3;
      uint32 trnseq_3                        :  3;
      uint32 trnseq_4                        :  3;
      uint32 cs_disable_trailer_valid_bit    :  1;
      uint32 dest_hdr_len                    :  8;
      uint32 reserved_24                     :  1;
      uint32 tx_holb_timer_overflow          :  1;
      uint32 tx_holb_timer_running           :  1;
      uint32 cs_required                     :  1;
      uint32 dps_tx_pop_cnt                  :  2;
      uint32 dps_tx_push_cnt                 :  2;
      uint32 reserved_32_35                  :  4;
      uint32 dcmp_dps_tx_cmd_inc             :  4;
      uint32 trnseq_ex_length                :  8;
      uint32 trnseq_4_length                 :  8;
      uint32 trnseq_4_offset                 :  8;
   } trnseq1_cs;

   /* dword 12	Trans sequence 2        ================================= IPv6 */
   PACK(struct)
   {
      uint32 trnseq_0_length        :  8;
      uint32 trnseq_0_offset        :  8;
      uint32 trnseq_1_length        :  8;
      uint32 trnseq_1_offset        :  8;
      uint32 trnseq_2_length        :  8;
      uint32 trnseq_2_offset        :  8;
      uint32 trnseq_3_length        :  8;
      uint32 trnseq_3_offset        :  8;
   } trnseq2;

   /* dword 13	FRAG rule - NAT         ================================= IPv6 */
   PACK(struct)
   {
      uint32 nat_ip_address         : 32;
      uint32 nat_ip_cs_diff         : 16;
      uint32 frag_dest_pipe         :  5;
      uint32 frag_nat_type          :  2;		/* src 1 ,dest  2, bypass 0 */
      uint32 frag_fr_ret            :  1;
      uint32 frag_protocol          :  8;
   } frag_rule_nat;

   /* dword 14	FRAG rule - IP          ================================= IPv6 */
   PACK(struct)
   {
      uint32 src_ip_address         : 32;
      uint32 dest_ip_address        : 32;
   } frag_rule_ip;

   /* dword 15	Reserved                ================================= IPv6 */
   PACK(struct)
   {
      uint32 reserved_0_31          : 32;   
      uint32 reserved_32_36         :  5;   
      uint32 frag_hdr_l             :  1;		/* 	Header locality field of Route Output (mentioned as S at few places) : L=0 -> Local RAM, L=1 -> System Memory
                                             Notice the polarity is opposite to FR_L/RT_L 
                                             */
      uint32 frag_header_offset     : 10;
      uint32 frag_id                : 16;
   } reserved;
}
ipa_Ipv6PacketContext;

/**
 * @brief   Structure of IP Packet CONTEXT
*/
typedef PACK(union)
{
   ipa_Ipv4PacketContext ipv4Packet; /**< for IPv4 Packet */
   ipa_Ipv6PacketContext ipv6Packet; /**< for IPv6 Packet */
}
ipa_IpPacketContext;

/**
 * @brief   Initialize Zip module
 *
*/
void zip_init(void);

/**
 * @brief   Process ZIP related notifications
 *
 * @param   [in] Notif info
*/
void  zip_process_notification(const notif_t &curNotif);

/**
 * @brief   IRQ Handler for Timer3 Interrupt 
*/
void timer3Int_Handler(void) __irq;

#ifdef UC_FEATURE_ZIP_TX_WA
/**
 * @brief   IRQ Handler for Timer1 Interrupt 
*/
void timer1Int_Handler(void) __irq;
#endif /* UC_FEATURE_ZIP_TX_WA */ 

#endif /* UC_FEATURE_ZIP */
#endif // ZIP_PROC_H
