#ifndef K10D_SETTINGS_CORE_OPS_D_H
#define K10D_SETTINGS_CORE_OPS_D_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SettingsCoreOpsD (72 core settings helpers from 167_, VA 0x10476f02..0x104780b0)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x10476f02..0x104780b0.
 */

void free_if_flag_set_10476f02(void *param_1,uint param_2);
cls_105aae4c * construct_cls_105aa4c0(cls_105aae4c *param_1);
void construct_cls_105aa4c0_object(uint32_t *param_1,uint param_2);
uint8_t FUN_10476f90(int param_1);
uint32_t test_two_bit_flags(void *param_1,int param_2);
int iterate_virtual_method_until_nonzero(int *param_1);
int poll_virtual_method_until_nonzero(int *param_1);
bool invoke_virtual_slot_4_10477064(int *param_1);
short count_set_bits_in_mask(void *param_1);
uint32_t toggle_bit_in_two_word_flags(void *param_1,int param_2);
uint32_t clear_and_set_flag_bit_1047712a(void *param_1,int param_2);
uint32_t allocate_heap_pool_block_10477182(void *param_1);
void release_heap_block_104771a2(void *param_1);
void allocate_from_heap_pool_two_104771c0(void *param_1);
void release_heap_block_104771e0(void *param_1);
uint make_bit_mask_from_index(void *param_1,byte param_2);
uint32_t * alloc_and_init_timer_object(uint32_t *param_1);
void delete_object_with_flag_10477248(void *param_1,uint param_2);
void record_sample_index_and_bounds(int *param_1,int param_2,uint32_t param_3);
void decrement_index_and_update_bounds(int *param_1,uint param_2);
void zero_clear_struct_array(uint32_t *param_1);
uint32_t read_bounded_array_element_10477358(int param_1,int param_2);
uint find_first_nonzero_entry(void *param_1,int param_2);
uint find_last_nonzero_array_element(void *param_1,int param_2);
int alloc_and_init_0x3c_object(void *param_1);
void free_heap_if_flag_set_1047740c(void *param_1,uint param_2);
bool copy_if_flag_set(uint8_t *param_1,uint8_t *param_2);
uint32_t copy_8_byte_block_if_valid(int param_1,char *param_2);
bool copy_five_bytes_if_type_is_five(int param_1,char *param_2);
uint32_t write_three_digit_decimal(int param_1,int param_2);
uint32_t copy_12_bytes_if_length_12(int param_1,char *param_2);
bool copy_four_bytes_if_len_four(int param_1,char *param_2);
uint32_t format_integer_as_four_digits_10477702(void *param_1,int param_2);
uint32_t FUN_104778ee(int param_1,int param_2,int param_3);
char * FUN_1047796e(int param_1);
int FUN_104779aa(int param_1);
short FUN_10477a34(int param_1);
int FUN_10477a62(int param_1);
int FUN_10477aaa(int param_1);
void copy_buffer_of_length(int param_1);
void copy_string_to_offset_10477b66(int param_1);
void copy_string_to_offset_10477b94(void *param_1);
void copy_string_to_offset_10477bc4(int param_1);
void write_field_at_offset_0x1a(int param_1);
uint32_t * cls_105aa568_new(uint32_t *param_1);
void cls_105aa568_delete(cls_105aa568 *param_1, uint param_2);
uint32_t copy_nine_words_into_object(void *param_1,uint32_t *param_2);
uint32_t return_true_constant_10477d6a(void);
uint32_t empty_stub_10477d6e(uint32_t param_1);
uint32_t dispatch_command_by_id_10477d70(int param_1,int param_2,uint32_t param_3);
int increment_two_counters_on_nonzero_check(int param_1, uint32_t param_2, uint32_t param_3);
int increment_counters_on_nonzero_check(int param_1, uint32_t param_2);
int decrement_counter_on_nonzero_result(int param_1, uint32_t param_2);
int decrement_counter_on_success(int param_1, uint32_t param_2);
uint32_t forward_field_at_offset_0x10(int param_1,int r5_in,void *r6_in);
uint32_t call_with_offset_c_field_10477e7a(int param_1, uint32_t param_2, uint32_t param_3);
uint32_t call_helper_with_offset_c_10477e9e(int param_1, uint32_t param_2, uint32_t param_3);
uint32_t unlink_node_and_call_handler(int param_1,int param_2);
uint32_t link_object_into_list_10477ee6(int param_1,int param_2);
uint32_t call_helper_on_field_c(int param_1, uint32_t param_2, uint32_t param_3);
uint32_t call_helper_with_offset_c_10477f30(int param_1, uint32_t param_2);
int call_helper_with_field_0x1c(int param_1,char *r5_in);
uint32_t FUN_10477f54(int param_1);
uint32_t call_with_offset_0x1c(int param_1);
uint32_t call_helper_with_offset_c_10477f82(int param_1);
void call_two_helpers_on_field_c(int param_1);
int accumulate_until_pointer_matches(int param_1);
uint32_t FUN_10477ffe(uint32_t param_1,short *param_2);
uint32_t call_helper_with_offset_0x1c(int param_1);
uint32_t invoke_virtual_method_with_params(int param_1,uint32_t param_2);
uint32_t invoke_virtual_method_0x60003(int param_1);
void init_zeroed_heap_struct(uint32_t *param_1);

#endif /* K10D_SETTINGS_CORE_OPS_D_H */
