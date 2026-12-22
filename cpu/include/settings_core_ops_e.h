#ifndef K10D_SETTINGS_CORE_OPS_E_H
#define K10D_SETTINGS_CORE_OPS_E_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SettingsCoreOpsE (72 core settings helpers from 167_, VA 0x104780e8..0x1047a608)
 * Consolidated from 167_settings_manager (72 functions).
 * VA range: 0x104780e8..0x1047a608.
 */

void free_heap_block_if_flagged_104780e8(void *param_1,uint param_2);
uint32_t get_or_create_sram_object_10478100(void);
uint32_t initialize_camera_state_object(void *param_1);
void invoke_virtual_slot_on_members(cls_105aa5b4 *param_1);
void invoke_virtual_methods_on_nine_members(cls_105aa5b4 *param_1);
uint32_t empty_virtual_slot5_104787ba(uint32_t param_1);
cls_1059e380 * cls_105aa5b4_new(cls_105aa5b4 *param_1);
void cls_105aa5b4_delete(cls_105aa5b4 *param_1,uint param_2);
uint32_t get_or_init_sram_buffer_10478858(void);
uint32_t parse_three_digit_ascii_value(uint32_t param_1,byte *param_2,ushort *param_3);
uint32_t check_five_byte_sequence(uint32_t param_1,int param_2);
uint32_t validate_iso_code_string(uint32_t param_1,void *param_2,ushort *param_3);
uint32_t check_four_bytes_match(uint32_t param_1,int param_2);
uint32_t check_key_state_bit(uint32_t param_1,int param_2);
void alloc_one_byte_if_null_10478a3c(int param_1);
void free_heap_if_flag_set_10478a50(int param_1,uint param_2);
uint FUN_10478a68(uint param_1,uint param_2);
uint32_t * cls_105aa5ec_new(uint32_t *param_1);
void cls_105aa5ec_delete(cls_105aa5ec *param_1, uint param_2);
void set_object_fields_and_notify(void *param_1,uint32_t *param_2);
uint32_t call_subroutine_and_return_one_10478b88(int param_1);
void release_two_object_refs_10478b92(int param_1);
uint32_t check_division_result_within_limit(int param_1);
uint32_t FUN_10478c52(int param_1);
bool FUN_10478c5a(int param_1,int param_2,int param_3);
int FUN_10478c90(int param_1);
uint32_t write_data_to_stream_object(int param_1);
uint32_t dispatch_on_short_flag(uint32_t param_1,short *param_2);
void FUN_10478d98(int param_1,ushort *param_2);
void clear_struct_fields_and_subblock(int param_1);
uint32_t dispatch_state_based_on_flag_10478e08(int param_1);
void FUN_10478e4c(int param_1,uint32_t param_2,uint32_t param_3);
int FUN_10478e56(int param_1);
void remove_list_entries_below_threshold(int param_1,int *param_2);
void remove_list_node_by_key(int param_1,int param_2,int *param_3);
int dispatch_virtual_method_sequence_10478f3a(int param_1,char *param_2);
bool check_and_cleanup_on_success(int param_1);
uint32_t parse_eeprom_calibration_data(int param_1,void *param_2);
int advance_pointer_past_crlf(uint32_t param_1,int *param_2);
uint32_t parse_three_digit_numeric_fields(uint32_t param_1,int param_2,short *param_3,short *param_4);
bool build_exif_string_from_list(int param_1,char *param_2);
bool allocate_and_concatenate_strings(void *param_1,char *param_2);
bool build_concatenated_string_buffer(void *param_1,char *param_2);
bool check_and_init_object_field(int param_1, uint32_t param_2);
bool initialize_sensor_readout_state(int param_1,uint16_t *param_2);
void build_default_path_string(uint32_t param_1,void *param_2,void *param_3);
void set_status_byte_from_flags(uint32_t param_1,void *param_2,void *param_3);
void format_ordered_numeric_fields(uint32_t param_1,char *param_2,void *param_3,int param_4,char param_5,
                 char param_6);
void format_integer_as_four_digits_1047a05a(uint32_t param_1,char *param_2,int param_3);
void write_two_digit_decimal(uint32_t param_1,char *param_2,int param_3);
int find_matching_entry_in_table(int param_1,int param_2);
void insert_node_into_sorted_list(int param_1,ushort *param_2);
void forward_two_struct_fields(int param_1,void *param_2);
void link_list_node(int param_1,void *param_2,void *param_3);
void iterate_linked_list_and_call_helper(int param_1);
void send_string_in_chunks(uint32_t param_1,char *param_2,void *param_3,void *param_4);
void alloc_two_word_pair_1047a414(uint32_t *param_1);
void free_if_flag_set_1047a434(void *param_1,uint param_2);
uint16_t * alloc_and_init_0x68_struct(uint16_t *param_1);
void free_object_if_flag_set_1047a4c0(void *param_1,uint param_2);
uint32_t * cls_105aa6e8_new(uint32_t *param_1);
void cls_105aa6e8_delete(cls_105aa6e8 *param_1, uint param_2);
uint32_t set_object_field_at_offset_4_1047a560(void *param_1,uint32_t *param_2);
uint32_t return_true_stub_1047a56a(void);
uint32_t empty_stub_1047a56e(uint32_t param_1);
uint32_t call_helper_with_second_field_1047a570(int param_1);
void call_function_with_second_field_1047a582(int param_1);
void call_function_with_offset_arg_1047a594(int param_1,int param_2,int param_3);
void call_function_with_second_field_1047a5a6(int param_1);
uint32_t allocate_and_init_buffer_1047a5b8(int param_1);
void call_helper_with_second_field_1047a5f6(int param_1);
uint32_t call_helper_with_second_field_1047a608(int param_1,short *r5_in);

#endif /* K10D_SETTINGS_CORE_OPS_E_H */
