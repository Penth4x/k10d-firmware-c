/* ---------------------------------------------------------------------------
 * settings_mgr_168.h — SettingsMgr168 module helpers (Target #194 Phase B,
 * 25 functions in cpu/src/common/settings_mgr_168.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_SETTINGS_MGR_168_H
#define K10D_SETTINGS_MGR_168_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void clear_field_if_two_checks_pass_1047bc58(int param_1);
int process_status_flags_and_dispatch(void *param_1);
bool check_and_cleanup_object_field(void *param_1);
int check_and_execute_object_action(void *param_1);
uint8_t configure_and_dispatch_event(int param_1,uint16_t *param_2,uint32_t param_3,int *param_4);
uint32_t process_object_with_helper_chain(int param_1,uint16_t *param_2,ushort *param_3);
uint32_t dispatch_state_transition_1047bfb0(int param_1,short *param_2,short *param_3);
void poll_state_until_stable(int param_1,ushort *param_2);
void poll_and_process_event_pair(int param_1,ushort *param_2,ushort *param_3);
uint32_t build_event_from_params(int param_1,uint16_t *param_2,uint32_t param_3,ushort *param_4,int *param_5);
void create_and_configure_object_1047c406(void *param_1);
void create_and_configure_object_1047c484(int param_1,uint32_t param_2);
uint32_t query_status_and_fill_result(int param_1,uint32_t *param_2);
uint32_t alloc_heap_block_pool2(uint32_t param_1,void *param_2);
void release_heap_block_1047c598(uint32_t param_1,void *param_2);
uint32_t copy_struct_and_invoke_virtual(int param_1,int param_2);
uint32_t update_object_state_and_notify_1047c5f4(int param_1,int param_2);
uint32_t dispatch_event_if_pending(int param_1,uint16_t *param_2);
uint32_t copy_and_notify_state_change(int param_1,int param_2);
uint32_t set_flag_from_state_and_update(int param_1,int *param_2);
uint32_t send_struct_via_handler(int param_1,uint16_t *param_2,uint32_t param_3);
void init_object_with_three_queries(int param_1);
void set_mode_flag_from_state(void *param_1);
void init_pair_zero_minus_one(uint32_t *param_1);
void free_if_flag_set_1047c8f8(void *param_1,uint param_2);

#endif /* K10D_SETTINGS_MGR_168_H */
