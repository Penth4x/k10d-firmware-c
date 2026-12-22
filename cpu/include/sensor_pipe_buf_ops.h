#ifndef K10D_SENSOR_PIPE_BUF_OPS_H
#define K10D_SENSOR_PIPE_BUF_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #216 SensorPipeBufOps (52 AE/sensor pipeline buffer helpers from 232_/234_): clean Phase-A consolidation
 * Consolidated from 232_menu_setting_manager, 234_settings_menu_init (52 functions).
 * VA range: 0x104c438a..0x104c9332.
 */

void cls_105b9574_delete(cls_105b9574 *param_1,uint param_2);
uint32_t init_object_subfields_104c4438(cls_105b9574 *param_1);
uint32_t FUN_104c447a(void);
uint32_t empty_stub_104c447e(uint32_t param_1);
uint32_t store_exposure_value_from_params(cls_105b9574 *param_1,int param_2,int *param_3);
void call_subroutine_on_field_0x48(int param_1, uint32_t param_x1);
void call_helper_on_field_0x48(int param_1);
void init_object_with_params_104c45a0(int param_1,void *param_2,uint32_t param_3,int param_4,uint32_t param_5,
                 uint32_t param_6,uint32_t param_7,uint32_t param_8,uint32_t param_9,
                 uint8_t param_10);
void init_object_with_three_fields_104c4608(int param_1,int param_2,uint32_t param_3);
void init_object_with_three_params_104c4638(int param_1,int param_2,uint32_t param_3);
void init_object_with_two_ids_104c4668(int param_1,void *param_2,uint16_t param_3,uint16_t param_4);
void init_object_with_three_fields_104c469e(int param_1,void *param_2,uint32_t param_3);
void init_object_with_two_ids_104c46ce(int param_1,void *param_2);
void init_object_with_three_params_104c46f8(int param_1,int param_2,uint32_t param_3);
void init_object_with_two_ids_104c4728(int param_1,int param_2,void *param_3,uint32_t param_4);
void init_object_with_three_fields_104c475e(int param_1,int param_2);
void init_object_with_two_ids_104c478a(int param_1,int param_2,uint16_t param_3,void *param_4);
void init_object_with_two_pointers_104c47c2(int param_1,int param_2,uint32_t param_3,void *param_4);
void call_helper_with_struct_field_104c4800(int param_1,int param_2);
void update_object_field_and_notify_104c4824(int param_1,int param_2);
void init_object_with_two_pointers_104c4868(int param_1,int param_2,uint32_t param_3,void *param_4);
void init_object_with_three_params_104c48a6(int param_1,void *param_2,uint32_t param_3);
void init_object_with_flag_and_callback(int param_1,void *param_2);
void init_object_with_flag_and_byte_104c4910(int param_1,void *param_2,uint8_t param_3);
void init_object_with_flag_and_byte_104c4948(int param_1,void *param_2,uint8_t param_3);
void init_object_with_two_ids_104c4980(int param_1,void *param_2,uint16_t param_3,uint32_t param_4);
void init_object_with_params_104c49b8(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5);
void init_object_with_params_104c4a00(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5);
void init_object_with_three_fields_104c4a48(int param_1,void *param_2,uint32_t param_3);
void init_object_with_four_params(int param_1,void *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
                 ,uint32_t param_6);
void init_object_with_param_block(int param_1,int param_2,uint32_t param_3,void *param_4,int param_5,
                 uint32_t param_6,uint32_t param_7,uint32_t param_8,uint32_t param_9,
                 uint32_t param_10,uint8_t param_11);
void init_object_with_seven_params(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5,
                 uint32_t param_6,uint32_t param_7,uint8_t param_8);
void init_struct_with_fields_and_flags(int param_1,void *param_2,uint32_t param_3,int param_4,uint32_t param_5,
                 uint32_t param_6,uint8_t param_7);
void init_object_with_three_fields_104c4be6(int param_1,void *param_2,uint32_t param_3);
void init_object_with_six_params(int param_1,void *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
                 ,uint32_t param_6,uint32_t param_7,uint32_t param_8);
void clear_flag_and_call_subroutine_104c4c74(int param_1);
void set_flag_and_call_callback(int param_1);
void dispatch_pending_event_flags_104c4ca8(cls_105b9574 *param_1);
uint32_t propagate_state_to_three_objects(int param_1,void *param_2,void *param_3,int param_4);
int process_sensor_readout_request_104c50e4(int param_1,void *param_2);
uint dispatch_param_based_on_flag(int param_1,void *param_2,void *param_3);
bool process_event_with_fallback(int param_1,int param_2,void *param_3);
int allocate_and_configure_three_buffers_104c5420(int param_1,int param_2,void *param_3);
int compare_and_update_state_blocks(int param_1,uint32_t *param_2,int param_3,int param_4);
int compare_two_structs_by_mode(int param_1,int param_2,void *param_3,void *param_4);
int dispatch_exposure_mode_handler(int param_1,void *param_2,int param_3,int param_4,int param_5);
uint32_t check_dimension_fit(uint32_t param_1,int param_2);
uint32_t test_two_mmio_writes(uint32_t param_1,uint32_t param_2);
void compute_and_store_two_word_result(int param_1,uint32_t param_2,uint32_t *param_3,uint32_t *param_4);
bool process_sensor_readout_request_104c8f5e(int param_1);
int compute_shifted_bitfield(uint32_t param_1,uint32_t *param_2,uint32_t param_3);
int process_event_with_state_update(int param_1,void *param_2,int param_3,int param_4,int param_5,uint param_6,
                uint32_t param_7);

#endif /* K10D_SENSOR_PIPE_BUF_OPS_H */
