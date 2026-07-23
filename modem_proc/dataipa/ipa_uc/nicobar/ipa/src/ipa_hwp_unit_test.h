#ifndef IPA_HWP_UNIT_TEST_H
#define IPA_HWP_UNIT_TEST_H

#include "comdef.h"
#include "global_defs.h"
#include "stdint.h"
#include "notif_mgr.h"

typedef enum
{
 DOORBELL_1               = 0,
	QMB_TEST_1               = 1, /* QMB Sync Read */
	QMB_TEST_2               = 2, /* QMB Async Read */
	QMB_TEST_3               = 3, /* QMB Sync Write */
	QMB_TEST_4               = 4, /* QMB Async Write */
	GSI_TEST_1               = 5,
	TIMER_TEST_0             = 6,
	TIMER_TEST_1             = 7,
	TIMER_TEST_2             = 8,
	TIMER_TEST_3             = 9,
	TIMER_TEST_4             = 10,
	TIMER_TEST_5             = 11,
	TIMER_TEST_6             = 12,
	IC_VERIFY_TEST_1         = 13,
	IC_VERIFY_TEST_2         = 14,
 	QMB_TEST_5               = 15,
 	QMB_TEST_6               = 16,
 	QMB_TEST_7               = 17,
 	QMB_TEST_8               = 18,
 	QMB_TEST_9               = 19,
 	QMB_TEST_10              = 20,
        GSI_TEST_2               = 21,
        GSI_TEST_3               = 22,	
}test_case_enum;


/***********************************************************************************
Test case table:

Test case_1    0   DB mbox1     
Test case_2    1   QMB Sync read
Test case_3    2   QMB ASYNC Read
Test case_4    3   QMB SYNC Write
Test case_5    4   QMB ASYNC Write 
Test case_6    5   GSI Data path verification
Test case_7    6   Timer test 1 - timer start, let it expire
Test case_8    7   TImer test 2 - timer start, stop and verify it stopped
Test case_9    8   Immediate command path verification.
Test case_10   9   Other variation of IC path verification.

************************************************************************************/
#pragma pack(push,1)
 
  typedef struct db_params_def_type
  {
    uint8_t mbox_num;
  }db_params_def_type;
 
 typedef struct qmb_params_def_type
 { 
  uint8_t qmb_op;
  uint8_t sync;
 uint8_t length;
  uint32_t location;
 uint32_t location_2;
 }qmb_params_def_type;
 
 
 typedef struct gsi_params_def_type
 {
   uint32_t rx_buffer;   
   uint32_t tx_buffer;
 }gsi_params_def_type;

 typedef struct timer_params_def_type
 {
   
   uint8_t timer_val;
 }timer_params_def_type;
 
 typedef struct ic_params_def_type
 {
  uint8_t timer_val;
 
 }ic_params_def_type; 
 
 typedef union params_t
 {
   db_params_def_type db_params_def;
   qmb_params_def_type qmb_params_def;
   gsi_params_def_type gsi_params_def;
   timer_params_def_type timer_params_def ;
   ic_params_def_type ic_params_def;   
 }params_t;
 
 
 typedef struct IpaHwp_UnitTestParams_t 
 {
   uint8 testcase_n;
   uint8 rsvd;
   params_t params;
 }IpaHwp_UnitTestParams_t;
#pragma pack(pop)

 extern IpaHwp_UnitTestParams_t memCopyCmdParams;
 
 void ut_mbox0Int_Handler(void) __irq;

 void ut_mbox1Int_Handler(void) __irq;

 void ut_mbox2Int_Handler(void) __irq;
 
 void ut_mbox3Int_Handler(void) __irq;
 
 void ut_Timer0Int_hdlr(void) ;

 void ut_Timer1Int_hdlr(void) ;

 void ut_Timer2Int_hdlr(void) ;

 void ut_Timer3Int_hdlr(void) ;
 
 uint32_t ipa_hwp_run_unit_test();
 
 uint32_t ipa_hwp_run_db_test_1();
 uint32_t ipa_hwp_run_db_test_2();
 uint32_t ipa_hwp_run_db_test_3();
 uint32_t ipa_hwp_run_db_test_4();
 void     DOORBELL_ut_Init(void);
 void     ipa_hwp_handle_qmb_op(uint8_t id); 
 
 void ut_ipa0Int_Handler(void);
void  ut_rx_handle_gsi_int(uint8_t id);
void  ut_tx_handle_gsi_int( uint8_t id);

void ipa_hwp_ut_ProcessNotification(notif_t *curNotif);
#define MBOX_GROUP_2 																																											2 
#define MBOX_GROUP_0                                           0
#define MBOX_GROUP_1                                           1
#define MBOX_GROUP_3                                           3                    
#define MBOX_MAX_GROUPS                                        4

#endif 
