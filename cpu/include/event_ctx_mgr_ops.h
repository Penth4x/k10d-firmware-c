#ifndef K10D_EVENT_CTX_MGR_OPS_H
#define K10D_EVENT_CTX_MGR_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * EventCtxMgrOps (28 flat C event context manager helpers).
 * Consolidated from cpu/src/117_event_context_manager/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

bool ecm_FUN_10432dce(int param_1);
uint32_t ecm_FUN_10432df0(int param_1);
bool ecm_check_bit2_of_field_at_offset_0x7c(void *param_1);
bool ecm_check_buffer_flag_bit6(void *param_1,int param_2);
uint32_t ecm_check_two_byte_flags_clear(int param_1);
uint32_t ecm_check_two_conditions_on_object(void *param_1);
int ecm_clone_object_with_sem_guard(int param_1,void *param_2);
void ecm_copy_five_values_between_objects(int param_1,void *param_2);
void ecm_copy_struct_under_semaphore(int param_1,void *param_2);
uint32_t ecm_dispatch_param_three_action(int param_1,void *param_2,int param_3);
void ecm_ec_event_enqueue(int param_1,int param_2);
void ecm_ec_post_evt_0x10(int param_1);
void ecm_execute_power_off_sequence_1043274e(void *param_1);
uint32_t ecm_execute_power_off_sequence_10432a9c(void *param_1,int param_2);
void ecm_invoke_virtual_method_with_id(uint32_t param_x0);
void ecm_mode_ctrl_on_status_b(int param_1);
void ecm_mode_ctrl_on_status_h_10432030(int param_1);
void ecm_mode_ctrl_on_status_h_104329b0(int param_1,void *param_2);
uint32_t ecm_poll_event_until_clear(void *param_1,int param_2);
uint32_t ecm_process_mode_transition_sequence(void *param_1);
bool ecm_query_status_flag_0x400(void *param_1,int param_2);
void ecm_set_flag_and_call_two_helpers_10432c64(int param_1);
void ecm_set_flag_at_offset_0x7c_1043209a(void *param_1,int param_2);
void ecm_set_flag_at_offset_0x9d(int param_1);
void ecm_set_flag_if_param_in_range_or_fields_nonzero(int param_1,int param_2);
void ecm_store_value_at_offset_0x3c(void *param_1,uint32_t param_2);
bool ecm_wait_for_flag_and_clear(void *param_1,int param_2);
bool ecm_wait_for_flag_then_clear_10431fa6(void *param_1,int param_2);

#endif /* K10D_EVENT_CTX_MGR_OPS_H */