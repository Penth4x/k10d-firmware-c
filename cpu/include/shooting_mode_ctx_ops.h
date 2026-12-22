#ifndef K10D_SHOOTING_MODE_CTX_OPS_H
#define K10D_SHOOTING_MODE_CTX_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * #222 ShootingModeCtxOps (45 shooting/mode context helpers from 102_/103_): clean Phase-A consolidation
 * Consolidated from 102_menu_param_access, 103_settings_ui_context (45 functions).
 * VA range: 0x104266ae..0x1042715e.
 */

cls_1059e05c * cls_1059e05c_new(cls_1059e05c *param_1);
void virtual_destructor_free_104266ce(uint32_t *param_1,uint param_2);
uint32_t lookup_setting_value_by_two_ids(void);
int compute_setting_offset_value(void);
uint32_t lookup_table_entry(void *param_1,int param_2,int param_3);
int lookup_table_value_minus_offset(void *param_1,int param_2,int param_3);
uint32_t return_0x8000_stub_1042682e(uint32_t param_x0);
uint32_t return_0x2000_stub_10426834(uint32_t param_x0);
void * get_or_create_sram_object_1042683a(void);
void init_class_1059e078_members(cls_1059e078 *param_1,uint32_t param_2,void *param_3,void *param_4);
void set_field_and_call_helper_10426b90(cls_1059e078 *param_1,uint16_t param_2);
void call_single_helper_10426ba4(uint32_t, uint32_t);
uint32_t get_setting_based_id(cls_1059e078 *param_1,int param_2);
void FUN_10426c10(int param_1,uint32_t param_2);
void FUN_10426c16(int param_1,uint32_t param_2);
uint32_t FUN_10426c1c(int param_1);
uint8_t FUN_10426c26(int param_1);
void FUN_10426c2c(int param_1,uint8_t param_2);
cls_1059e078 * apply_mode_dependent_setting_10426c32(cls_1059e078 *param_1,int param_2);
uint32_t empty_stub_10426d74(uint32_t param_1);
uint32_t empty_stub_10426d76(uint32_t param_1);
int cls_1059e078_new(cls_1059e078 *param_1,uint32_t param_2,void *r6_in,void *r7_in);
void cls_1059e078_delete(cls_1059e078 *param_1,uint param_2);
void cls_1059e100_new(uint32_t *obj_ptr);
void reset_vtable_and_free_if_owned_10426e76(cls_1059e100 *param_1, uint param_2);
 uint32_t * cls_1059e128_new(void *obj);
void cls_1059e128_delete(cls_1059e128 *param_1,uint param_2);
bool set_pointer_if_null(void *obj, void *value);
uint32_t return_1_stub_10427004(void);
uint32_t invoke_virtual_method_on_object_10427008(cls_105bb314 *param_1,uint32_t param_2);
uint32_t return_1_stub_10427052(void);
uint32_t invoke_virtual_method_on_object_10427056(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t call_helper_with_0x50000(uint32_t param_1,uint32_t param_2);
void loop_virtual_ops_on_object(cls_105bb314 *param_1);
uint32_t empty_stub_10427148(uint32_t param_1);
uint32_t empty_stub_1042714a(uint32_t param_1);
uint32_t empty_stub_1042714c(uint32_t param_1);
uint32_t empty_stub_1042714e(uint32_t param_1);
uint32_t return_0_stub_10427150(void);
uint32_t empty_stub_10427154(uint32_t param_1);
uint32_t empty_stub_10427156(uint32_t param_1);
uint32_t empty_stub_10427158(uint32_t param_1);
uint32_t empty_stub_1042715a(uint32_t param_1);
uint32_t empty_stub_1042715c(uint32_t param_1);
bool set_object_reference_and_check_flags(uint param_1,int *param_2);

#endif /* K10D_SHOOTING_MODE_CTX_OPS_H */
