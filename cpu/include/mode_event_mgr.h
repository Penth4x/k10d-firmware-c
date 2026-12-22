/* Target #196 Phase B: ModeEventMgr (cpu/src/common/mode_event_mgr.c) declarations.
 * 22 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_MODE_EVENT_MGR_H
#define K10D_MODE_EVENT_MGR_H

#include "frv_intrinsics.h"

#include "structs.h"

void set_flag_at_offset_0x84_10430ea0(int param_1);
int mode_ctrl_execute_action(int param_1,int param_2,int param_3,uint8_t param_4);
int dispatch_mode_transition_10430fa2(int param_1,int param_2,int param_3,int param_4);
uint32_t dispatch_mode_event_locked(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
int set_mode_flag_and_update_ctrl(int param_1,int param_2,int param_3,uint32_t param_4);
void loop_receive_and_dispatch_message(void *param_1);
uint32_t dispatch_power_off_steps(void *param_1,uint param_2);
int send_two_byte_mailbox_message(int param_1,void *param_2);
void process_event_and_release(int param_1,uint32_t *param_2);
uint32_t mode_ctrl_lock(cls_1059f088 *mode_ctrl, int block);
void mode_ctrl_unlock(void *param_1);
uint32_t mode0_activate(void *param_1,uint32_t *param_2,int *param_3);
uint32_t mode1_activate_ready(void *param_1,uint32_t *param_2,int *param_3);
uint32_t mode2_activate(void *param_1,uint32_t *param_2,int *param_3);
uint32_t mode3_activate_menu(void *param_1,uint32_t *param_2);
uint32_t mode4_activate(void *param_1,uint32_t *param_2,int *param_3);
void mode_ctrl_process_event(int param_1,void *param_2);
uint32_t dispatch_event_with_state_check_10431c74(int param_1,void *param_2);
uint32_t call_two_helpers_on_struct_fields_10431d46(int param_1,void *param_2);
uint32_t call_two_helpers_on_struct_fields_10431d72(int param_1,void *param_2);
uint32_t call_helper_with_offset_0x30(int param_1,void *param_2);
uint32_t call_three_helpers_on_object_10431db2(int param_1,void *param_2);

#endif /* K10D_MODE_EVENT_MGR_H */
