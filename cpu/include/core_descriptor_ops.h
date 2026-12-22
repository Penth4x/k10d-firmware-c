#ifndef K10D_CORE_DESCRIPTOR_OPS_H
#define K10D_CORE_DESCRIPTOR_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #221 CoreDescriptorOps (66 core descriptor/exposure table helpers from 108_): clean Phase-A consolidation
 * Consolidated from 108_menu_descriptor_builder (66 functions).
 * VA range: 0x10429930..0x1042c170.
 */

void settings_load_from_flash(void);
uint32_t FUN_1042994a(void);
uint32_t FUN_10429952(void);
uint32_t return_0x1a2_stub_1042995a(void);
uint32_t get_sram_address_0x8001dedc(void);
void * return_static_data_pointer(uint32_t param_x0);
void allocate_buffer_from_descriptor_10429978(void);
void write_four_values_to_sram(uint32_t param_x0);
void initialize_sram_block_10429a28(uint32_t param_1,int param_2);
void write_three_word_buffer(uint32_t param_1,int param_2);
void call_helper_with_constant_and_param(uint32_t param_1,int *param_2);
void call_helper_with_fixed_arg(uint32_t param_1,int *param_2);
void call_two_helpers_with_param_10429b46(uint32_t param_1,int param_2);
uint32_t * cls_1059e5b8_new(uint32_t *param_1);
void cls_1059e5b8_delete(cls_1059e5b8 *param_1, uint param_2);
uint32_t copy_state_fields_from_source(int param_1, uint32_t param_x1);
uint32_t return_1_stub_10429c74(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_10429c78(uint32_t param_1);
uint32_t set_flag_if_param2_is_0xa0017(int param_1,int param_2);
uint32_t dispatch_mode_transition_10429c9a(int param_1,uint32_t param_2,int param_3);
uint32_t dispatch_sensor_readout_mode(int param_1,uint32_t param_2,int param_3);
uint32_t populate_eight_entry_array(int param_1,int *param_2);
uint32_t extract_three_values_from_object(int param_1,int *param_2);
uint32_t * cls_1059e680_new(uint32_t *param_1);
void cls_1059e680_delete(cls_1059e680 *param_1, uint param_2);
uint32_t initialize_object_from_globals(int param_1, uint32_t param_x1);
uint32_t return_1_stub_1042a3c0(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_1042a3c4(uint32_t param_1);
uint32_t dispatch_mode_command_1042a3c6(cls_1059e680 *param_1,uint32_t param_2,int param_3);
uint32_t invoke_object_method_by_index(int param_1,int param_2,uint32_t param_3);
uint32_t query_object_property(int param_1,int param_2,uint *param_3);
uint32_t set_property_on_object(int param_1,int param_2,uint32_t param_3);
uint32_t get_object_field_by_index(int param_1,int param_2,uint32_t *param_3,uint32_t param_4);
void free_object_if_flag_set_1042a81c(int param_1,uint param_2);
uint32_t * cls_1059e728_new(uint32_t *param_1);
void cls_1059e728_delete(cls_1059e728 *param_1, uint param_2);
uint32_t copy_three_fields_from_source_1042a8ba(int param_1, uint32_t param_x1);
uint32_t return_1_stub_1042a8e8(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_1042a8ec(uint32_t param_1);
uint32_t check_state_and_dispatch_1042a8ee(cls_1059e728 *param_1,uint32_t param_2,int param_3);
uint32_t dispatch_mode_data_transfer(cls_1059e728 *param_1,uint32_t param_2,int param_3);
uint32_t build_exposure_parameter_table_1042af90(int param_1,uint *param_2);
uint32_t * cls_1059e7c8_new(uint32_t *param_1);
void cls_1059e7c8_delete(cls_1059e7c8 *param_1, uint param_2);
uint32_t copy_three_fields_from_source_1042b4aa(int param_1, uint32_t param_x1);
uint32_t return_1_stub_1042b4d8(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_1042b4dc(uint32_t param_1);
uint32_t check_state_and_return_code(cls_1059e7c8 *param_1,uint32_t param_2,int param_3);
int dispatch_command_by_type_1042b546(cls_1059e7c8 *param_1,uint32_t param_2,int param_3);
uint32_t read_two_values_from_object_1042b964(int param_1,int *param_2);
uint8_t FUN_1042b9c6(int param_1);
void set_flag_and_call_helper_1042b9cc(int param_1, uint32_t, uint32_t);
uint32_t return_0x81_stub_1042b9e6(void);
uint32_t return_0x81_stub_1042b9ea(void);
uint pack_four_bytes_big_endian_1042b9ee(uint32_t param_1,uint param_2,int param_3,int param_4,byte param_5);
uint32_t * cls_1059e87c_new(uint32_t *param_1,uint8_t param_2,uint8_t param_3);
void cls_1059e87c_delete(cls_1059e87c *param_1, uint param_2);
uint32_t dispatch_virtual_by_byte_match(int *param_1,uint32_t param_2,int param_3);
uint32_t * cls_1059e9b4_new(uint32_t *param_1);
void cls_1059e9b4_delete(cls_1059e9b4 *param_1, uint param_2);
uint32_t populate_struct_from_three_sources(int param_1, uint32_t param_x1);
uint32_t return_1_stub_1042bc22(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_1042bc26(uint32_t param_1);
uint32_t validate_id_and_set_flag_1042bc28(int param_1,int param_2);
int dispatch_mode_command_1042bce0(int param_1,uint32_t param_2,int param_3);
int dispatch_command_by_id_1042c170(int param_1,uint32_t param_2,int param_3);

#endif /* K10D_CORE_DESCRIPTOR_OPS_H */
