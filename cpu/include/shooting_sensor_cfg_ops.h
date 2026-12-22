#ifndef K10D_SHOOTING_SENSOR_CFG_OPS_H
#define K10D_SHOOTING_SENSOR_CFG_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #220 ShootingSensorCfgOps (47 shooting/sensor config helpers from 257_): clean Phase-A consolidation
 * Consolidated from 257_sr_debug_interface (47 functions).
 * VA range: 0x104f2902..0x104f3aae.
 */

int check_mode_flag_condition(int param_1);
uint query_object_via_temp_buffer_104f29ac(int param_1);
uint query_object_via_temp_buffer_104f29f6(int param_1);
bool check_object_slot_two_equals_one_104f2a40(int param_1);
uint query_object_slot_two(int param_1);
bool check_object_slot_two_equals_one_104f2ad8(int param_1);
bool check_object_slot_two_equals_one_104f2b26(int param_1);
bool check_object_property_equals_one(int param_1);
bool check_class_method_result(int param_1);
uint query_object_via_temp_buffer_104f2c10(int param_1);
uint query_object_byte_property_104f2c5a(int param_1);
uint read_byte_via_virtual_slot(int param_1);
uint query_object_byte_property_104f2cee(int param_1);
uint32_t get_field_from_context(uint32_t param_1,void *param_2);
uint32_t check_state_mismatch(int param_1);
uint32_t forward_three_arg_call(int param_1,uint32_t param_2,uint16_t param_3,void *param_4);
uint32_t set_setting_and_dispatch(int param_1,int param_2);
uint32_t get_setting_0xa0(int param_1);
void write_value_to_struct_offset_104f2e56(uint32_t param_1,uint16_t param_2);
int query_object_via_temp_buffer_104f2e7a(int param_1);
uint32_t get_setting_0xce(int param_1);
uint32_t return_0x10_stub_104f2ed6(uint32_t param_x0);
uint32_t call_helper_with_object_field_104f2eda(int param_1);
int read_twenty_byte_buffer(int param_1,uint8_t *param_2);
uint32_t return_0x10_stub_104f30aa(uint32_t param_x0);
uint32_t call_function_on_object_field_104f30ae(int param_1);
void extract_sixteen_shorts_from_object(int param_1,uint16_t *param_2);
void extract_four_short_fields(int param_1,uint16_t *param_2);
int clamp_value_to_signed_byte(int param_1);
void extract_byte_from_virtual_query(int param_1,uint8_t *param_2);
void construct_and_call_with_param_104f3368(int param_1,void *param_2);
void construct_and_call_with_param_104f33b0(int param_1,void *param_2);
uint32_t query_object_via_temp_buffer_104f33f6(int param_1);
void call_two_helpers_on_stack_object(int param_1,void *param_2);
void extract_eight_byte_record(int param_1,uint8_t *param_2);
uint query_object_state_flag_104f357a(void);
uint32_t reset_and_query_state(void);
uint32_t * cls_105c39a4_new(uint32_t *param_1);
void cls_105c39a4_delete(cls_105c39a4 *param_1,uint param_2);
uint32_t init_object_subfields_104f36ca(cls_105c39a4 *param_1);
uint32_t call_helper_with_constant_args_104f36fa(void);
uint32_t empty_stub_104f3716(uint32_t param_1);
uint32_t handle_event_0x200001(cls_105c39a4 *param_1,int param_2,int param_3);
void process_event_0x600001(cls_105c39a4 *param_1,int *param_2);
void build_and_send_struct(int param_1,uint32_t *param_2);
void free_object_if_flag_set_104f3a8c(int param_1,uint param_2);
void free_object_if_flag_set_104f3aae(int param_1,uint param_2);

#endif /* K10D_SHOOTING_SENSOR_CFG_OPS_H */
