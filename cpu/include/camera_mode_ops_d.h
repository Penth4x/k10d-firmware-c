#ifndef K10D_CAMERA_MODE_OPS_D_H
#define K10D_CAMERA_MODE_OPS_D_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * CameraModeOpsD (63 camera mode/shooting helpers from 255_, VA 0x104ed518..0x104efa02)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104ed518..0x104efa02.
 */

uint32_t return_constant_one_104ed518(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ed51c(uint32_t param_1);
void invoke_virtual_method_on_pair(cls_105c2c2c *param_1,int param_2,int *param_3);
uint32_t * cls_105c2c74_new(uint32_t *param_1);
void cls_105c2c74_delete(cls_105c2c74 *param_1,uint param_2);
uint32_t store_result_at_offset_eight_104ed5dc(cls_105c2c74 *param_1);
uint32_t return_one_stub_104ed600(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ed604(uint32_t param_1);
void write_struct_fields_to_object(cls_105c2c74 *param_1,int param_2,int *param_3);
uint32_t * cls_105c2cdc_new(uint32_t *param_1);
void cls_105c2cdc_delete(cls_105c2cdc *param_1,uint param_2);
uint32_t store_result_at_offset_eight_104ed82c(cls_105c2cdc *param_1);
uint32_t return_one_stub_104ed850(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104ed854(uint32_t param_1);
void read_two_values_via_handle(cls_105c2cdc *param_1,int param_2,int param_3);
void free_object_if_flag_set_104ed8f8(int param_1,uint param_2);
void free_object_if_flag_set_104ed91a(int param_1,uint param_2);
void cls_105f91c0_delete_2(int param_1,uint param_2);
void alloc_or_zero_four_words(uint32_t *param_1);
void free_heap_if_flag_set_104ed9d0(int param_1,uint param_2);
void alloc_and_zero_16_bytes_104ed9e8(uint32_t *param_1);
void free_heap_if_flag_set_104eda10(int param_1,uint param_2);
uint32_t * cls_105c2d24_new(uint32_t *param_1);
void cls_105c2d24_delete(cls_105c2d24 *param_1,uint param_2);
uint32_t return_constant_one_104edd0a(uint32_t param_x0, uint32_t param_x1);
uint32_t return_constant_one_104edd0e(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_104edd12(uint32_t param_1);
void dispatch_parameter_update(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5);
void compute_aperture_scale_factors(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5);
void compute_sensor_readout_params(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5);
void compute_wb_gain_from_meter(int param_1,ushort *param_2,int param_3,int param_4,ushort *param_5);
void compute_ratio_of_three_arrays(uint32_t param_1,ushort *param_2,ushort *param_3,ushort *param_4,int param_5);
void populate_struct_from_sources(uint32_t param_1,int param_2,ushort *param_3,ushort *param_4,int param_5,
                 int param_6);
void copy_two_point_arrays_to_struct(uint32_t param_1,uint16_t *param_2,uint16_t *param_3,uint16_t param_4,
                 int param_5);
void cls_105f91c0_delete_3(int param_1,uint param_2);
void alloc_or_zero_16_byte_block(uint32_t *param_1);
void free_heap_if_flag_set_104ef02e(int param_1,uint param_2);
void alloc_and_zero_sixteen_bytes_104ef046(uint32_t *param_1);
void free_heap_if_flag_set_104ef06e(int param_1,uint param_2);
uint32_t * cls_105c2de4_new(uint32_t *param_1);
void cls_105c2de4_delete(cls_105c2de4 *param_1,uint param_2);
uint32_t read_three_word_values_into_struct(cls_105c2de4 *param_1);
uint32_t initialize_object_with_two_calls(cls_105c2de4 *param_1);
void call_subroutine_on_offset_field_104ef18e(cls_105c2de4 *param_1);
void init_stack_buffer_with_constants(uint32_t param_x0);
void forward_params_to_subroutine(int param_1,ushort *param_2,ushort *param_3,int param_4,int param_5);
uint32_t empty_stub_104ef29e(uint32_t param_1);
void dispatch_ten_param_calls(int param_1,uint16_t *param_2);
uint32_t * cls_105c2e20_new(uint32_t *param_1);
void cls_105c2e20_delete(cls_105c2e20 *param_1,uint param_2);
uint32_t init_object_with_virtual_call_104ef3fc(cls_105c2e20 *param_1);
uint32_t clear_flag_if_set_104ef454(cls_105c2e20 *param_1);
void invoke_virtual_slot_4_on_nested_object_104ef480(cls_105c2e20 *param_1);
uint32_t call_helper_on_offset_field_104ef4a4(cls_105c2e20 *param_1,int param_2);
void write_exposure_params_to_mmio(int param_1,uint8_t *param_2);
void init_object_with_four_calls_104ef7b8(int param_1,int param_2,void *param_3);
void release_object_resources_104ef7f8(int param_1);
uint32_t * cls_105c2e90_new(uint32_t *param_1);
void cls_105c2e90_delete(cls_105c2e90 *param_1,uint param_2);
uint32_t populate_object_from_globals(cls_105c2e90 *param_1);
uint32_t copy_field_from_global_struct(cls_105c2e90 *param_1);
uint32_t empty_stub_104efa00(uint32_t param_1);
uint32_t validate_event_id_and_set_flag(cls_105c2e90 *param_1,int param_2);

#endif /* K10D_CAMERA_MODE_OPS_D_H */
