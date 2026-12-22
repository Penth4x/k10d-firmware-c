#ifndef K10D_MODE_EVENT_OPS_H
#define K10D_MODE_EVENT_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #213 ModeEventOps (45 mode/event state helpers from 120_/121_/122_): clean Phase-A consolidation
 * Consolidated from 120_sr_menu_driver, 121_menu_item_state, 122_menu_state_manager (45 functions).
 * VA range: 0x10433cee..0x10434d94.
 */

uint8_t read_byte_at_offset_0x15(int param_1);
uint8_t read_byte_at_offset_0x16(int param_1);
uint8_t FUN_10433cfa(int param_1);
uint8_t FUN_10433d00(int param_1);
bool check_setting_0x99_enabled(int param_1);
uint32_t check_setting_0x97_active(int param_1);
bool check_setting_0xd2_enabled(int param_1);
uint32_t process_settings_event(int param_1,int *param_2);
bool check_setting_0x9e_enabled(int param_1);
void call_subroutine_with_offset_0x34(int param_1);
void call_helper_on_field_0x34(int param_1);
void power_off_save_settings(int param_1);
void toggle_flag_and_call_handler_10433f62(int param_1);
void call_helper_on_struct_field_10433fa6(uint32_t param_x0);
void call_helper_on_struct_field_10433fc0(uint32_t param_x0);
void call_helper_on_struct_field_10433fda(uint32_t param_x0);
void call_helper_on_struct_field_10433ff4(uint32_t param_x0);
void call_helper_on_struct_field_1043400e(uint32_t param_x0);
void call_helper_on_struct_field_10434028(uint32_t param_x0);
void call_helper_on_struct_field_10434042(uint32_t param_x0);
uint get_byte_from_struct_field(void);
void call_helper_on_struct_field_10434076(uint32_t param_x0);
uint32_t check_first_run_flags(int param_1);
void init_object_and_check_field(void *param_1);
void refresh_settings_and_propagate_mode(int param_1,int *param_2,int param_3);
void forward_two_fields_to_helper_104341e4(int param_1);
void apply_settings_change(int param_1,int param_2,int param_3);
uint32_t update_mode_state_if_valid(int param_1,int param_2);
uint32_t apply_settings_and_dispatch(int param_1,int param_2,int param_3);
void refresh_settings_if_dirty_10434368(int param_1);
void refresh_settings_if_changed_104343a0(int param_1);
void refresh_settings_if_changed_104343d8(int param_1);
void process_mode_setting_updates(int param_1,int param_2);
void FUN_1043462c(int param_1);
void resubmit_cpucom_context(int param_1);
void update_status_flags_from_params(int param_1,void *param_2,int param_3);
void set_flag_and_conditional_call(int param_1,int param_2,int param_3);
uint32_t get_standby_timeout_ms(int param_1);
int scan_key_table_and_report(int param_1,int *param_2);
void reset_settings_subblocks(int param_1);
void update_settings_status_flags(int param_1,int param_2);
uint32_t compute_exposure_value_from_settings(int param_1,int param_2);
bool check_field_at_offset_0x1c(int param_1);
uint32_t dispatch_event_by_type_10434c16(uint32_t param_1,void *param_2,uint param_3);
uint32_t init_and_set_value_10434d94(uint32_t param_1,void *param_2,int param_3);
uint8_t read_byte_at_offset_0x14(int param_1);

#endif /* K10D_MODE_EVENT_OPS_H */
