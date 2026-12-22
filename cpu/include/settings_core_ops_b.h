#ifndef K10D_SETTINGS_CORE_OPS_B_H
#define K10D_SETTINGS_CORE_OPS_B_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SettingsCoreOpsB (72 core settings helpers from 167_, VA 0x10474dfa..0x10475f5a)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x10474dfa..0x10475f5a.
 */

uint32_t dispatch_three_way_on_param2(uint32_t param_1,int param_2,void *param_3);
uint32_t query_and_store_pair(int param_1,uint16_t *param_2);
uint32_t validate_and_update_pair(int param_1,ushort *param_2);
uint32_t update_pair_if_changed(int param_1,ushort *param_2);
int iterate_until_condition_met(int param_1,int param_2);
int poll_until_target_value(int param_1,int param_2);
void alloc_and_zero_struct_104750ba(uint32_t *param_1);
void free_heap_if_flag_set_104750de(void *param_1,uint param_2);
int return_max_of_two_104750f6(int param_1,int param_2);
uint32_t * cls_105aa40c_new(uint32_t *param_1);
void cls_105aa40c_delete(cls_105aa40c *param_1, uint param_2);
uint32_t initialize_object_from_source_104751a0(void *param_1,uint32_t *param_2);
uint32_t return_true_stub_104751d0(void);
void call_single_helper_104751d4(uint32_t);
uint32_t allocate_and_bind_object_104751dc(int param_1,void *param_2,int param_3);
bool invoke_virtual_slot_two_and_update(int param_1,uint32_t param_2);
void iterate_and_invoke_object_list(int param_1);
uint32_t call_helper_with_offset_pointer_104752e2(int param_1,uint32_t param_2);
uint FUN_104752ec(int param_1);
short add_offset_to_struct_field(int param_1);
ushort FUN_10475306(int param_1);
short FUN_10475326(int param_1);
uint get_value_from_struct_field(int param_1,uint param_2);
uint get_curve_point_value(int param_1,uint param_2);
ushort clamp_counter_to_100_999(int param_1);
uint32_t poll_flag_until_timeout(int param_1,int param_2,int *param_3);
uint32_t process_event_with_retry_10475438(int param_1);
void iterate_and_invoke_virtual_methods(int param_1);
uint32_t process_object_via_virtual_call(int param_1,uint32_t param_2,uint16_t *param_3);
void update_max_value_if_larger(int param_1,int param_2);
void alloc_two_word_pair_1047562e(uint32_t *param_1);
void free_if_heap_flag_set_1047564e(void *param_1,uint param_2);
cls_105c12a0 * construct_cls_105aa3ec(cls_105c12a0 *param_1);
void init_class_105aa3ec_object(uint32_t *param_1,uint param_2);
void write_bytes_and_clear_flag(int param_1,void *param_2);
int FUN_104756ec(int param_1);
void set_flag_and_call_on_zero(int param_1,int param_2);
uint8_t FUN_10475700(int param_1);
uint32_t allocate_heap_pool2_block(void *param_1);
void release_heap_block_10475726(void *param_1);
void allocate_from_heap_pool_two_10475744(void *param_1);
void release_heap_block_10475764(void *param_1);
void clear_struct_field_at_offset_4(int param_1);
int alloc_and_init_0x20_object(void *param_1);
void delete_object_if_owned(void *param_1,uint param_2);
void record_sample_index_in_buffer(int *param_1,uint32_t param_2,uint32_t param_3);
void decrement_timer_and_rearm(int *param_1,uint32_t param_2);
void zero_initialize_900_word_buffer(int *param_1);
uint32_t get_bounded_array_element(int *param_1, uint32_t param_2);
uint find_first_nonzero_in_table(int *param_1,short param_2);
uint find_last_nonzero_index(int *param_1,short param_2);
int subtract_100_from_param(uint32_t param_1,short param_2);
uint32_t get_or_create_ram_object(void);
uint32_t store_result_at_offset_four_104759b2(void *param_1);
uint32_t return_1_stub_104759ce(void);
uint32_t empty_stub_104759d2(uint32_t param_1);
void dispatch_on_first_char(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
uint32_t dispatch_on_flag_check(uint32_t param_1,char *param_2,uint16_t *param_3,uint16_t *param_4);
void call_init_then_dispatch_two_params(int param_1,int param_2, uint32_t param_3);
void format_two_byte_pair_as_ascii(uint32_t param_1,int param_2,uint32_t param_3,int param_4);
void format_int_as_three_digit_string(uint32_t param_1,char *param_2,int param_3);
bool check_operation_via_helper(int param_1,void *param_2);
uint32_t compare_and_apply_two_fields(uint32_t param_1,char *param_2,uint16_t *param_3,uint16_t *param_4);
uint32_t compare_two_digit_ascii_value(uint32_t param_1,byte *param_2,uint param_3);
uint32_t check_two_digit_ascii_value(uint32_t param_1,byte *param_2,uint param_3);
uint32_t * cls_105aa448_new(uint32_t *param_1);
void cls_105aa448_delete(cls_105aa448 *param_1, uint param_2);
uint32_t get_or_create_singleton_10475f06(void);
uint32_t store_result_at_offset_four_10475f38(void *param_1);
uint32_t return_1_stub_10475f54(void);
uint32_t empty_stub_10475f58(uint32_t param_1);
bool call_three_param_helpers(int param_1,void *param_2,int param_3,int param_4,byte param_5);

#endif /* K10D_SETTINGS_CORE_OPS_B_H */
