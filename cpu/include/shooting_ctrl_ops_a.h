#ifndef K10D_SHOOTING_CTRL_OPS_A_H
#define K10D_SHOOTING_CTRL_OPS_A_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ShootingCtrlOpsA (38 shooting control helpers from 256_, VA 0x104efd0c..0x104f1371)
 * Consolidated from 256_debug_menu_settings (38 functions).
 * VA range: 0x104efd0c..0x104f0f28.
 */

void store_param_and_call_helper(int param_1,uint32_t param_2,uint32_t param_3);
uint8_t FUN_104efd30(int param_1);
void call_helper_with_offset_and_flag_104efd36(int param_1,int param_2);
void set_setting_and_notify_object(int param_1,int param_2);
void update_three_settings_by_mode(int param_1,uint32_t param_2,int param_3);
uint32_t get_mode_dependent_setting_104efe82(int param_1,int param_2);
uint32_t compute_exposure_params(int param_1,int param_2);
uint compute_value_from_object_state(int param_1,int param_2);
void update_six_settings_from_calcs(int param_1, uint32_t param_2, uint32_t param_3, uint32_t param_x3);
uint32_t get_setting_by_mode_index_104f01e2(int param_1,int param_2);
uint32_t get_mode_dependent_setting_104f0252(int param_1,int param_2);
uint32_t lookup_shutter_speed_value(uint32_t param_1,uint32_t param_2);
uint32_t map_iso_to_index(uint32_t param_1,int param_2);
uint32_t select_string_by_index_and_copy(uint32_t param_1,uint32_t param_2,void *param_3,void *param_4);
uint32_t map_mode_index_to_group(uint32_t param_1,uint32_t param_2);
uint32_t normalize_mode_index(uint32_t param_1,uint32_t param_2);
uint32_t map_even_index_to_odd_104f0610(uint32_t param_1,uint32_t param_2);
uint32_t map_even_index_to_odd_104f063e(uint32_t param_1,uint32_t param_2);
uint32_t map_index_to_next_value(uint32_t param_1,uint32_t param_2);
int adjust_index_value(uint32_t param_1,int param_2);
uint32_t get_setting_0xb3(int param_1);
uint32_t classify_state_by_two_checks(int param_1);
uint32_t get_setting_0xb4(int param_1);
uint32_t check_buffer_size_by_type(int param_1,int param_2);
void set_setting_based_on_check(int param_1,uint32_t param_2);
uint32_t get_setting_by_mode_flag_104f07f4(int param_1);
uint32_t check_value_in_range_9_to_11(int param_1);
void set_setting_based_on_flag_104f0860(int param_1,uint32_t param_2);
uint32_t get_setting_by_mode_flag_104f08ac(int param_1);
void set_setting_by_index_check(int param_1,uint32_t param_2);
uint32_t get_setting_by_mode_flag_104f0946(int param_1);
void set_mode_dependent_settings(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t read_setting_by_index(int param_1,uint param_2);
uint32_t get_setting_by_index_and_mode(int param_1,uint param_2);
uint32_t get_setting_by_mode_index_104f0e20(int param_1,int param_2);
void set_setting_by_mode_and_index(int param_1,uint32_t param_2,int param_3);
uint32_t get_setting_0xc3(int param_1);
uint32_t select_and_copy_rodata_entry(uint32_t param_1,uint32_t param_2,void *r6_in,void *r7_in);

#endif /* K10D_SHOOTING_CTRL_OPS_A_H */
