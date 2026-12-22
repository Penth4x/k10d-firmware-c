/* Target #211 Phase B: module_settings_mgr_243 (cpu/src/common/module_settings_mgr_243.c) declarations.
 * 16 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_MODULE_SETTINGS_MGR_243_H
#define K10D_MODULE_SETTINGS_MGR_243_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t thunk_FUN_104d105a_104d0e00(void);
uint32_t thunk_FUN_104d105a_104d0e24(void);
uint32_t thunk_FUN_104d105a_104d0e48(void);
uint32_t return_constant_0x82(void);
uint32_t return_constant_0x83(void);
uint32_t return_zero_stub_104d105a(void);
uint32_t dispatch_settings_command(cls_105b9bd0 *param_1,uint32_t param_2,int param_3);
bool check_field_at_offset_0x18(int param_1);
uint32_t validate_and_set_setting(int param_1,int param_2,uint param_3);
uint32_t read_setting_from_object(int param_1,int param_2,uint32_t *param_3);
uint32_t dispatch_two_ops_on_subobject(int param_1,uint32_t param_2);
void free_object_if_flag_set_104d1c10(int param_1,uint param_2);
uint32_t * cls_105b9e6c_new(uint32_t *param_1);
void cls_105b9e6c_delete(cls_105b9e6c *param_1, uint param_2);
uint32_t populate_struct_from_three_getters(int param_1, uint32_t param_x1);
uint32_t dispatch_settings_change_command(cls_105b9e6c *param_1,uint32_t param_2,int param_3);

#endif /* K10D_MODULE_SETTINGS_MGR_243_H */
