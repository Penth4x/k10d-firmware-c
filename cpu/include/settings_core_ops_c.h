#ifndef K10D_SETTINGS_CORE_OPS_C_H
#define K10D_SETTINGS_CORE_OPS_C_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SettingsCoreOpsC (72 core settings helpers from 167_, VA 0x10475f86..0x10476ee6)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x10475f86..0x10476ee6.
 */

void copy_four_bytes_from_source(int param_1,int param_2,int param_3,int param_4);
void write_integer_as_four_ascii_digits(uint32_t param_1,int param_2,int param_3);
bool allocate_and_init_buffer_10476180(uint32_t param_1,int param_2,int param_3);
uint32_t * cls_105aa470_new(uint32_t *param_1);
void cls_105aa470_delete(cls_105aa470 *param_1, uint param_2);
uint32_t * cls_105aa498_new(uint32_t *param_1);
void cls_105aa498_delete(cls_105aa498 *param_1, uint param_2);
uint32_t copy_struct_and_init_buffer(void *param_1,uint32_t *param_2);
uint32_t return_true_stub_10476330(void);
void call_subobject_method_with_arg_3_10476334(int param_1);
uint32_t call_helper_on_field_at_offset_8_10476348(int param_1);
uint32_t invoke_virtual_slot_two_and_store_result(int param_1,uint32_t param_2,uint32_t param_3);
void call_helper_with_offset8_value_104763ac(int param_1);
void call_subroutine_with_offset_c_104763be(int param_1);
uint32_t execute_three_step_operation(int param_1,uint16_t *param_2,int *param_3);
uint32_t process_event_with_callback_10476426(int param_1,uint16_t *param_2,uint32_t param_3,int param_4);
bool check_and_fetch_value_10476550(int param_1,uint32_t param_2,uint32_t *param_3);
uint32_t call_helper_or_fallback(int param_1,uint32_t param_2);
bool check_and_fetch_value_104765a4(int param_1,uint32_t param_2,uint32_t *param_3);
uint32_t call_two_helpers_if_first_succeeds(int param_1,uint16_t *param_2,int *param_3);
uint32_t dispatch_param_by_type_10476604(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t call_vtable_slot_at_offset_c(int param_1);
uint32_t call_helper_with_offset_c_10476666(int param_1);
uint32_t call_with_offset_c_field_10476678(int param_1);
uint32_t call_with_offset_c_field_1047668a(int param_1, uint32_t param_2);
uint32_t call_subroutine_with_offset_c_1047669c(int param_1, uint32_t param_2);
uint32_t call_subroutine_with_offset_c_104766ae(int param_1,uint32_t param_2);
void forward_param_to_callee_104766c0(int param_1,void *param_2);
void call_subroutine_with_offset_c_104766d2(int param_1, uint32_t param_x1);
void call_subroutine_with_offset_c_104766e4(int param_1, uint32_t param_x1, uint32_t param_x2);
uint32_t read_field_at_offset_eight_104766f6(int param_1,uint32_t *param_2);
void call_helper_with_offset8_value_10476712(int param_1, uint32_t, uint32_t);
bool check_flag_at_offset_8(int param_1,uint32_t param_2,int *param_3);
uint32_t iterate_and_process_list_entries(int param_1,int param_2);
uint32_t call_function_at_offset_8_104767d4(int param_1);
uint32_t call_helper_with_field_at_offset_8_104767e6(int param_1);
uint32_t call_function_at_offset_8_104767f8(int param_1);
uint32_t call_helper_with_offset8_param(int param_1);
uint32_t call_helper_on_field_at_offset_8_1047681c(int param_1, uint32_t param_2);
uint32_t call_subroutine_with_offset8(int param_1, uint32_t param_2);
void forward_three_args_to_helper_10476840(int param_1,void *param_2,int param_3);
void call_helper_with_field_at_offset_8_10476852(int param_1, uint32_t param_x1);
uint32_t call_helper_with_field_at_offset_8_10476864(int param_1,uint32_t param_2);
int call_helper_with_offset_0x16(int param_1,uint32_t param_2);
uint32_t iterate_and_write_object_list(int param_1,int param_2);
uint32_t iterate_and_dispatch_list_items(int param_1,int param_2);
uint32_t iterate_list_and_notify(int param_1,int param_2);
void alloc_and_zero_16_bytes_104769e6(uint32_t *param_1);
void free_if_heap_flag_set_10476a0e(void *param_1,uint param_2);
int clamp_min_value(int param_1,int param_2);
uint32_t * cls_105aa4f0_new(uint32_t *param_1);
void cls_105aa4f0_delete(cls_105aa4f0 *param_1, uint param_2);
uint32_t store_value_and_timestamp(void *param_1,uint32_t *param_2);
uint32_t return_constant_one_10476ada(void);
void call_single_helper_10476ade(uint32_t);
void iterate_and_invoke_slot_two(int param_1);
uint32_t allocate_and_link_event_object(int param_1,void *param_2);
uint32_t read_field_at_offset_c(int param_1, uint32_t param_2);
void iterate_and_process_range_items(int param_1);
bool invoke_object_method_and_update(int param_1,uint32_t param_2);
uint32_t process_object_event_10476c66(int param_1,uint32_t param_2,int param_3);
uint FUN_10476cca(int param_1);
short count_matching_entries_in_range(int param_1);
uint16_t read_offset_0x12_field(int param_1);
uint16_t FUN_10476d2e(int param_1);
uint lookup_value_by_key(int param_1,uint param_2);
uint get_cached_value_by_key(int param_1,uint param_2);
ushort clamp_counter_to_range(int param_1);
uint32_t iterate_and_count_successes(int param_1,int param_2,int *param_3);
uint32_t update_state_on_mismatch(int param_1,uint32_t param_2);
void update_short_max_value(int param_1,int param_2);
void alloc_zeroed_word_10476ee6(uint32_t *param_1);

#endif /* K10D_SETTINGS_CORE_OPS_C_H */
