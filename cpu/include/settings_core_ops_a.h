#ifndef K10D_SETTINGS_CORE_OPS_A_H
#define K10D_SETTINGS_CORE_OPS_A_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SettingsCoreOpsA (73 core settings helpers from 166_/167_, VA 0x104732da..0x10474de6)
 * Consolidated from 166_settings_manager, 167_settings_manager (73 functions).
 * VA range: 0x104732da..0x10474de6.
 */

int FUN_104732da(int param_1,int param_2);
int return_max_of_two_104732e2(int param_1,int param_2);
int clamp_lower_bound(int param_1,int param_2);
uint32_t * cls_105aa324_new(uint32_t *param_1);
void cls_105aa324_delete(cls_105aa324 *param_1, uint param_2);
uint32_t initialize_object_from_source_1047338c(void *param_1,uint32_t *param_2);
uint32_t return_true_stub_104733d4(void);
uint32_t empty_stub_104733d8(uint32_t param_1);
uint32_t check_two_condition_flags_104733da(int param_1);
uint32_t process_event_and_update_state_10473420(int param_1,uint32_t *param_2,char *param_3);
bool invoke_virtual_method_on_object_10473510(int param_1,uint32_t *param_2);
int compute_exposure_compensation_value_10473590(int param_1,char *param_2);
uint32_t check_value_in_range_100_999(int param_1);
int update_short_value_if_changed(int param_1,char *param_2,short *param_3);
uint increment_file_number_if_needed(int param_1,char *param_2);
bool process_object_event_and_notify(int param_1,uint32_t param_2,void *param_3);
uint32_t update_object_state_field(int param_1,int param_2,void *param_3,uint32_t param_4);
void alloc_and_zero_small_struct_10473bc6(uint32_t *param_1);
void free_if_flag_set_10473bea(void *param_1,uint param_2);
uint32_t * cls_105aa34c_new(uint32_t *param_1);
void cls_105aa34c_delete(cls_105aa34c *param_1, uint param_2);
uint32_t initialize_object_from_source_10473c96(void *param_1,uint32_t *param_2);
uint32_t return_true_stub_10473d10(void);
void release_two_pointers_10473d14(int param_1);
int dispatch_by_type_field_10473d3c(int param_1,int param_2);
uint32_t execute_two_step_operation(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t attempt_two_step_operation(int param_1,uint32_t param_2,uint32_t param_3);
int iterate_until_match_or_done(int param_1);
uint32_t iterate_until_match_or_stop(int param_1,uint32_t param_2);
int iterate_and_apply_list_entries(int param_1,uint32_t param_2,int *param_3);
uint32_t process_event_with_retry_10473fae(int param_1,int param_2);
void empty_stub_10474128(void);
uint32_t process_event_with_callback_10474134(int param_1,int param_2,uint32_t param_3);
void empty_stub_104742b2(void);
uint32_t process_event_with_callback_104742be(int param_1,uint32_t param_2);
bool dispatch_state_handler_and_notify(int param_1);
bool invoke_virtual_method_0x61001(int param_1,uint16_t param_2,uint16_t param_3);
int accumulate_loop_values(int param_1);
int count_entries_with_value_one(int param_1);
int compute_difference_of_two_values(int param_1,uint32_t param_2);
void alloc_and_zero_small_struct_104744d8(uint32_t *param_1);
void free_if_flag_set_104744fc(void *param_1,uint param_2);
uint32_t * cls_105aa374_new(uint32_t *param_1);
void cls_105aa374_delete(cls_105aa374 *param_1, uint param_2);
uint32_t copy_three_fields_into_object(void *param_1,uint32_t *param_2);
uint32_t return_true_stub_104745ca(void);
uint32_t empty_stub_104745ce(uint32_t param_1);
uint32_t register_event_handler_104745d0(int param_1,uint32_t *param_2);
bool invoke_virtual_method_slot_5(int param_1,uint32_t *param_2);
void alloc_and_zero_small_struct_10474764(uint32_t *param_1);
void free_if_flag_set_10474788(void *param_1,uint param_2);
uint32_t * cls_105aa39c_new(uint32_t *param_1);
void cls_105aa39c_delete(cls_105aa39c *param_1, uint param_2);
uint32_t initialize_object_from_source_10474834(void *param_1,uint32_t *param_2);
uint32_t return_true_constant_104748ae(void);
void release_two_object_refs_104748b2(int param_1);
uint32_t dispatch_param_by_type_id(int param_1,int param_2);
uint32_t call_two_helpers_and_return_status(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
int retry_operation_until_state_changes(int param_1,uint32_t param_2);
uint32_t iterate_list_until_error(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t process_event_with_retry_10474a2e(int param_1,int param_2,int param_3);
bool dispatch_mode_handler_and_notify(int param_1);
bool invoke_virtual_method_0x62001(int param_1,uint16_t param_2,uint16_t param_3);
int accumulate_values_in_range(int param_1);
int count_entries_with_value_two(int param_1);
uint32_t call_helper_with_stack_out_param(int param_1,uint32_t param_2);
void alloc_and_zero_small_block(uint32_t *param_1);
void free_heap_block_if_flagged_10474d1e(void *param_1,uint param_2);
uint32_t * cls_105aa3c4_new(uint32_t *param_1);
void cls_105aa3c4_delete(cls_105aa3c4 *param_1, uint param_2);
uint32_t copy_two_words_and_init_buffer(void *param_1,uint32_t *param_2);
uint32_t return_constant_one_10474de2(void);
void call_subobject_method_with_arg_3_10474de6(int param_1);

#endif /* K10D_SETTINGS_CORE_OPS_A_H */
