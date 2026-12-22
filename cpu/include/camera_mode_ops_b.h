#ifndef K10D_CAMERA_MODE_OPS_B_H
#define K10D_CAMERA_MODE_OPS_B_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * CameraModeOpsB (63 camera mode/shooting helpers from 255_, VA 0x104ea168..0x104eb596)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104ea168..0x104eb596.
 */

uint32_t return_0_stub_104ea168(void);
uint32_t return_0_stub_104ea16c(void);
uint32_t return_0_stub_104ea170(void);
uint32_t return_0_stub_104ea174(void);
uint32_t return_0_stub_104ea178(void);
uint32_t return_0_stub_104ea17c(void);
uint32_t return_0_stub_104ea180(void);
uint32_t return_0_stub_104ea184(void);
uint32_t return_0_stub_104ea188(void);
uint32_t return_0_stub_104ea18c(void);
uint32_t return_0_stub_104ea190(void);
uint32_t return_0_stub_104ea194(void);
uint32_t return_0_stub_104ea198(void);
uint32_t return_1_stub_104ea19c(void);
uint32_t return_0_stub_104ea1a0(void);
uint32_t return_0_stub_104ea1a4(void);
uint32_t return_0_stub_104ea1a8(void);
uint32_t return_0_stub_104ea1ac(void);
uint32_t return_0_stub_104ea1b0(void);
uint32_t return_0_stub_104ea1b4(void);
uint32_t return_1_stub_104ea1b8(void);
uint32_t return_0_stub_104ea1bc(void);
uint32_t return_0_stub_104ea1c0(void);
uint32_t * cls_105c2050_new(uint32_t *param_1);
void cls_105c2050_delete(cls_105c2050 *param_1,uint param_2);
uint32_t invoke_virtual_slot_7_104ea29c(cls_105c2050 *param_1);
uint32_t invoke_virtual_slot_8_on_member(cls_105c2050 *param_1,uint32_t param_2);
uint32_t dispatch_virtual_call_on_flag(cls_105c2050 *param_1,uint param_2);
uint32_t return_1_stub_104ea326(void);
void dispatch_mode_event_request(cls_105c2050 *param_1,uint param_2,uint32_t param_3);
void copy_fields_into_linked_object(void *param_1);
void invoke_virtual_slot_12_104ea3ae(cls_105c2050 *param_1,uint32_t param_2);
void invoke_virtual_slot_13_104ea3ca(cls_105c2050 *param_1);
cls_105b81b0 * cls_105c20d0_new(cls_105c20d0 *param_1);
void cls_105c20d0_delete(cls_105c20d0 *param_1,uint param_2);
uint32_t return_1_stub_104ea460(void);
void FUN_104ea464(int param_1);
uint32_t invoke_object_method_if_enabled(cls_105c20d0 *param_1);
int get_status_or_default_five(cls_105c20d0 *param_1);
int call_virtual_slot_and_fallback_104ea4d6(cls_105c20d0 *param_1);
uint32_t return_5_stub_104ea504(void);
int call_virtual_slot_and_fallback_104ea508(cls_105c20d0 *param_1);
void FUN_104ea536(int param_1,uint32_t param_2);
int dispatch_on_state_field_104ea53c(int param_1);
uint32_t set_flag_and_call_helper_104ea572(int param_1);
int set_field_and_query_object(int param_1);
int check_and_clear_flag_on_result(int param_1);
byte get_cached_high_nibble(void);
ushort read_dat_50000000_upper_nibble(void);
int cls_105c23c4_new(cls_105c23c4 *param_1);
void cls_105c23c4_delete(cls_105c23c4 *param_1,uint param_2);
uint32_t set_state_and_increment_counter(cls_105c23c4 *param_1);
void * get_or_create_singleton_object_104ea7f6(void);
uint32_t init_camera_pipeline_objects(cls_105c26f0 *param_1);
void FUN_104eab7a(int param_1,uint32_t param_2);
uint32_t invoke_virtual_slot_two_and_three(cls_105c26f0 *param_1);
void call_four_initializers_104eabd0(cls_105c26f0 *param_1);
uint32_t FUN_104eabfc(int param_1);
uint32_t FUN_104eac02(int param_1);
void allocate_and_register_subobjects(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,
                 uint32_t param_9);
void invoke_virtual_slot_two_on_members_104eb276(int param_1);
void initialize_object_subsystems_104eb426(int param_1,uint32_t param_2,uint32_t param_3);
void invoke_virtual_slot_two_on_two_objects_104eb596(int param_1);

#endif /* K10D_CAMERA_MODE_OPS_B_H */
