#ifndef K10D_CAMERA_MODE_OPS_C_H
#define K10D_CAMERA_MODE_OPS_C_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * CameraModeOpsC (63 camera mode/shooting helpers from 255_, VA 0x104eb5da..0x104ed4f4)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104eb5da..0x104ed4f4.
 */

void initialize_object_subsystem_104eb5da(int param_1);
void invoke_virtual_slot_4_104eb672(int param_1);
cls_1059e380 * cls_105c26f0_new(cls_105c26f0 *param_1);
void cls_105c26f0_delete(cls_105c26f0 *param_1,uint param_2);
void destroy_object_members_104eb792(int param_1);
void store_ptr_and_free_if_flagged(uint32_t *param_1,uint param_2);
void free_object_if_flag_set_104eb8f6(uint32_t *param_1,uint param_2);
uint32_t * cls_105c2720_new(uint32_t *param_1);
void cls_105c2720_delete(cls_105c2720 *param_1,uint param_2);
uint32_t store_query_result_at_offset_8_104eb9c4(cls_105c2720 *param_1);
uint32_t return_one_stub_104eb9e8(uint32_t param_x0);
uint32_t empty_stub_104eb9ec(uint32_t param_1);
void write_parameter_block_to_target(cls_105c2720 *param_1,int param_2,uint32_t *param_3);
uint32_t * cls_105c2968_new(uint32_t *param_1);
void cls_105c2968_delete(cls_105c2968 *param_1,uint param_2);
uint32_t store_result_at_offset_eight_104ebc8e(cls_105c2968 *param_1);
uint32_t return_one_stub_104ebcb2(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ebcb6(uint32_t param_1);
void write_sensor_config_block(cls_105c2968 *param_1,int param_2,int *param_3);
uint32_t * cls_105c29b0_new(uint32_t *param_1);
void cls_105c29b0_delete(cls_105c29b0 *param_1,uint param_2);
uint32_t store_query_result_at_offset_8_104ebe80(cls_105c29b0 *param_1);
uint32_t return_one_stub_104ebea4(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ebea8(uint32_t param_1);
void write_three_values_to_target_104ebeaa(cls_105c29b0 *param_1,int param_2,int *param_3);
uint32_t * cls_105c29f8_new(uint32_t *param_1);
void cls_105c29f8_delete(cls_105c29f8 *param_1,uint param_2);
uint32_t store_query_result_at_offset_8_104ebf8e(cls_105c29f8 *param_1);
uint32_t return_one_stub_104ebfb2(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ebfb6(uint32_t param_1);
void apply_wb_gain_matrix(cls_105c29f8 *param_1,int param_2,int *param_3);
void cls_105c2a40_new(cls_105c2a40 *param_1);
void reset_vtable_and_free_if_owned_104ec364(cls_105c2a40 *param_1, uint param_2);
uint32_t * cls_105c2a58_new(uint32_t *param_1);
void cls_105c2a58_delete(cls_105c2a58 *param_1,uint param_2);
uint32_t store_query_result_at_offset_8_104ec422(cls_105c2a58 *param_1);
uint32_t virtual_slot3_stub_104ec446(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ec44a(uint32_t param_1);
void write_sensor_frame_data(cls_105c2a58 *param_1,int param_2,int param_3);
void free_object_if_flag_set_104ec594(int param_1,uint param_2);
void deallocate_object_if_flagged_104ec5b6(int param_1,uint param_2);
uint32_t * cls_105c2b6c_new(uint32_t *param_1);
void cls_105c2b6c_delete(cls_105c2b6c *param_1,uint param_2);
uint32_t invoke_subobject_slot_two(cls_105c2b6c *param_1,uint32_t param_2);
uint32_t initialize_object_subfields_104ec8d6(cls_105c2b6c *param_1,uint32_t param_2);
void initialize_ten_subobjects(cls_105c2b6c *param_1);
void update_state_dependent_params(int param_1,int param_2,int param_3,int param_4);
void free_object_if_flag_set_104ed21e(int param_1,uint param_2);
void free_object_if_flag_set_104ed240(int param_1,uint param_2);
void cls_105f91c0_delete(int param_1,uint param_2);
void alloc_and_zero_16_bytes_104ed2cc(uint32_t *param_1);
void free_heap_if_flag_set_104ed2f6(int param_1,uint param_2);
void alloc_and_zero_16_bytes_104ed30e(uint32_t *param_1);
void free_heap_if_flag_set_104ed336(int param_1,uint param_2);
uint32_t * cls_105c2be4_new(uint32_t *param_1);
void cls_105c2be4_delete(cls_105c2be4 *param_1,uint param_2);
uint32_t store_query_result_at_offset_8_104ed3ec(cls_105c2be4 *param_1);
uint32_t return_constant_one_104ed410(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ed414(uint32_t param_1);
void call_virtual_with_six_short_args(cls_105c2be4 *param_1,int param_2,int *param_3);
uint32_t * cls_105c2c2c_new(uint32_t *param_1);
void cls_105c2c2c_delete(cls_105c2c2c *param_1,uint param_2);
uint32_t store_query_result_at_offset_8_104ed4f4(cls_105c2c2c *param_1);
int compute_offset_from_field(int param_1);
uint32_t FUN_10522002(int param_1);
uint32_t FUN_10522008(int param_1);

#endif /* K10D_CAMERA_MODE_OPS_C_H */
