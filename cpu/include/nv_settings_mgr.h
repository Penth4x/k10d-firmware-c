/* ---------------------------------------------------------------------------
 * nv_settings_mgr.h — NvSettingsMgr (vtable 0x105ab8ac, 0x88 bytes: manages block0/block1/30 NV module flash blocks), 30 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef NV_SETTINGS_MGR_H
#define NV_SETTINGS_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t nv_settings_mgr_init(void *param_1);
uint32_t nv_settings_mgr_start(void *param_1);
uint32_t nv_settings_mgr_stop(uint32_t param_1);
uint32_t * nv_settings_mgr_new(uint32_t *param_1);
void nv_settings_mgr_delete(cls_105ab8ac *param_1, uint param_2);
void nv_settings_mgr_reset_all_defaults(void *param_1);
void nv_settings_mgr_load_all(void *param_1);
void nv_settings_mgr_validate_all(void *param_1);
int nv_settings_mgr_save_all(void *param_1);
void nv_settings_mgr_reset_block0(int param_1);
void nv_settings_mgr_load_block0(int param_1);
void nv_settings_mgr_validate_block0(void *param_1);
uint32_t nv_settings_mgr_save_block0(int param_1);
uint32_t nv_settings_mgr_get_block1(int param_1);
void nv_settings_mgr_reset_block1(void *param_1);
void nv_settings_mgr_load_block1(void *param_1);
void nv_settings_mgr_validate_block1(void *param_1);
uint32_t nv_settings_mgr_save_block1(int param_1);
uint32_t nv_settings_mgr_get_module(cls_105ab8ac *obj, int idx);
void nv_settings_mgr_reset_modules(void *param_1);
void nv_settings_mgr_load_modules(void *param_1);
void nv_settings_mgr_validate_modules(void *param_1);
int nv_settings_mgr_save_modules(void *param_1);
void nv_settings_mgr_apply_module_flags(void *param_1,int param_2);
uint32_t nv_settings_mgr_collect_module_status(void *param_1,int param_2);
int nv_settings_mgr_verify_flash(int param_1);
uint32_t nv_settings_mgr_set_block0(void *param_1,int param_2);
uint32_t nv_settings_mgr_set_block1(void *param_1,int param_2);
uint32_t nv_settings_mgr_set_module(void *param_1,int param_2,int param_3);
uint32_t nv_settings_mgr_get_block0(void *param_1);

#endif /* NV_SETTINGS_MGR_H */
