#ifndef K10D_SHOOTING_CTRL_OPS_B_H
#define K10D_SHOOTING_CTRL_OPS_B_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ShootingCtrlOpsB (84 shooting control helpers from 256_, VA 0x104f1372..0x104f2854)
 * Consolidated from 256_debug_menu_settings (84 functions).
 * VA range: 0x104f1372..0x104f2854.
 */

void set_bit_in_object_field(uint32_t param_1,int param_2);
bool test_bit_in_object_field(uint32_t param_x0);
void set_flag_bit1_in_word_at_offset_0x18(uint32_t param_1,int param_2);
bool check_status_bit1(uint32_t param_x0);
void set_setting_based_on_flag_104f142e(int param_1,uint32_t param_2);
uint get_setting_by_mode_flag_104f147e(int param_1,int param_2);
void update_setting_based_on_check(int param_1,uint32_t param_2);
uint32_t get_setting_or_compute_value(int param_1,int param_2);
uint32_t query_object_property_via_temp_104f15c4(int param_1);
void update_two_settings_by_mode(int param_1,uint32_t param_2,int param_3);
uint32_t get_setting_by_mode_flag_104f16cc(int param_1,int param_2);
uint32_t map_index_to_code_104f1714(uint32_t param_1,uint32_t param_2);
uint32_t map_index_to_offset_104f1742(uint32_t param_1,uint32_t param_2);
uint32_t select_and_copy_string_by_index(uint32_t param_1,uint32_t param_2,void *param_3,void *param_4);
uint32_t get_setting_0xb2(int param_1);
uint32_t get_setting_delay_ms_104f1820(int param_1);
uint32_t get_setting_delay_ms_104f1868(int param_1);
bool check_setting_0x74_is_one(int param_1);
bool check_setting_0x75_is_one(int param_1);
bool check_setting_0x76_is_one(int param_1);
bool check_setting_0x81_is_one(int param_1);
void set_setting_0x81_flag(int param_1,int param_2);
bool check_setting_0x77_is_one(int param_1);
void read_setting_at_offset_0xcc(int param_1);
uint query_object_property_byte_104f1978(int param_1);
uint query_object_byte_property_104f19c4(int param_1);
uint query_object_byte_at_offset(int param_1);
int query_object_via_temp_buffer_104f1a6c(int param_1);
uint query_object_byte_property_104f1ab6(int param_1);
uint32_t call_two_helpers_in_sequence_104f1b02(int param_1);
uint8_t query_object_property_25(int param_1);
uint check_object_property_43(int param_1);
uint32_t map_index_to_byte_count(uint32_t param_1,uint32_t param_2);
uint32_t return_0x18_stub_104f1c36(void);
uint32_t FUN_104f1c3a(uint32_t param_1,uint32_t param_2);
uint32_t call_helper_on_field_0x24(int param_1);
uint32_t get_setting_0x96(int param_1);
uint32_t get_setting_0xa3(int param_1);
uint32_t get_setting_0xa4(int param_1);
uint32_t get_setting_0xc4(int param_1);
uint32_t get_setting_0xc5(int param_1);
uint32_t get_setting_0xc6(int param_1);
uint32_t get_setting_199(int param_1);
uint32_t get_setting_at_offset_0xbc(int param_1);
uint32_t get_setting_200(int param_1);
void dispatch_event_with_two_objects_104f1d3a(int param_1,uint param_2,int param_3,void *param_4,uint32_t param_5);
void dispatch_event_with_two_objects_104f1dd8(int param_1,uint param_2,int param_3,void *param_4,uint32_t param_5);
uint query_object_property_via_temp_104f1e76(int param_1);
uint query_object_via_temp_buffer_104f1ec2(int param_1);
uint query_object_byte_property_104f1f0e(int param_1);
uint32_t build_and_send_sensor_config(int param_1,uint param_2);
uint query_object_via_temp_buffer_104f2056(int param_1);
uint query_object_byte_property_104f20a2(int param_1);
uint query_object_property_as_short(int param_1);
uint32_t get_setting_0xc2(int param_1);
uint32_t read_setting_by_mode_flag(int param_1);
uint32_t get_setting_by_mode_flag_104f2180(int param_1);
uint32_t get_setting_by_mode_flag_104f21dc(int param_1);
uint32_t get_setting_by_mode_flag_104f2238(int param_1);
uint32_t query_object_property_byte_104f2294(int param_1);
uint32_t select_setting_id_by_probe(int param_1);
uint32_t get_setting_with_fallback(int param_1);
uint32_t read_setting_by_id(int param_1);
bool check_object_property_value(int param_1);
bool check_string_length_equals_30(int param_1);
void forward_two_fields_to_helper_104f243e(int param_1);
uint debug_mode_wrapper(void);
uint32_t query_object_property_via_temp_104f2482(int param_1);
bool check_object_property_e(int param_1);
bool check_object_property_15(int param_1);
bool query_object_property_via_temp_104f2570(int param_1);
uint32_t get_setting_by_two_probe_flags(int param_1);
int read_four_values_and_call_helper(int param_1);
uint32_t get_setting_by_probe_result(int param_1);
void set_setting_from_probe_result(int param_1,uint32_t param_2);
void read_setting_0xa9(int param_1);
void set_flag_at_offset_0x10(int param_1,int param_2);
bool check_object_flag_at_offset_0x14(int param_1);
bool check_setting_0xbb_is_one(int param_1);
uint query_object_via_temp_buffer_104f2788(int param_1);
bool check_setting_0xd2_is_one(int param_1);
bool check_string_length_limit(int param_1);
uint32_t get_setting_99(int param_1);
uint32_t FUN_104f2854(uint32_t param_1,uint32_t param_2);

#endif /* K10D_SHOOTING_CTRL_OPS_B_H */
