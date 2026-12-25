#ifndef K10D_SHOOTING_TELEMETRY_OPS_H
#define K10D_SHOOTING_TELEMETRY_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ShootingTelemetryOps (33 shooting telemetry/state helpers from 267_/281_)
 * Consolidated from 267_test_mode_state, 281_test_mode_telemetry (33 functions).
 * VA range: 0x10506452..0x10525d56.
 */

cls_105a6d8c * construct_large_camera_object(cls_105a6d8c *cam_obj);
void delete_object_and_members(uint32_t *param_1,uint param_2);
void test_mode_state_reset(void *param_1);
void bind_struct_fields_to_object(int param_1);
void zero_eight_words_at_offsets(void *param_1);
uint32_t * cls_105d5104_new(uint32_t *param_1);
void cls_105d5104_delete(cls_105d5104 *param_1,uint param_2);
uint32_t update_object_pointer_and_notify(cls_105d5104 *param_1);
uint32_t shooting_telem_vtable_ret1_a(void);
uint32_t shooting_telem_vtable_identity_a(uint32_t param_1);
uint32_t shooting_telem_vtable_ret0_a(void);
uint32_t shooting_telem_vtable_ret1_b(void);
uint find_index_in_byte_table(uint32_t param_1,uint param_2);
uint32_t shooting_telem_vtable_call_helper_ret0_a(void *param_1);
uint32_t dispatch_param_based_on_two_flags(int *param_1);
void call_helper_with_object_and_value(int *param_1);
uint32_t update_entry_and_dispatch(int *param_1,int param_2,uint param_3);
uint32_t extract_and_dispatch_two_byte_pairs(int *param_1,void *param_2);
uint32_t shooting_telem_vtable_call_helper_ret0_b(void *param_1);
uint32_t build_and_send_two_byte_command(void *param_1);
uint32_t shooting_telem_vtable_call_helper_ret0_c(void *param_1);
uint32_t test_mode_config_singleton(void);
uint32_t shooting_telem_vtable_ret1_c(void);
uint32_t shooting_telem_vtable_ret1_d(void);
uint32_t shooting_telem_vtable_identity_b(uint32_t param_1);
void exposure_cfg_loader(int param_1,int *param_2,int param_3);
void copy_settings_to_destination_buffer(uint32_t param_1,int param_2);
void apply_setting_pair_to_target(int param_1,uint8_t param_2,int param_3);
uint8_t read_byte_at_offset_4(int param_1);
void update_setting_pair_from_working_copy(int param_1);
bool call_virtual_slot_two_with_arg_nine(uint32_t param_1,int param_2);
void emit_state_values_to_stream(uint32_t param_1,int param_2,int param_3);
void send_data_blocks_via_channel(uint32_t param_1,int param_2,int param_3,int param_4,void *param_5);

#endif /* K10D_SHOOTING_TELEMETRY_OPS_H */
