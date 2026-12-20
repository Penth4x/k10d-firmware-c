/* ---------------------------------------------------------------------------
 * nv_settings_mgr.h — NvSettingsMgr (vtable 0x105ab8ac, 0x88 bytes: manages block0/block1/30 NV module flash blocks), 30 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef NV_SETTINGS_MGR_H
#define NV_SETTINGS_MGR_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct NvSettingsMgr {
  uint32_t vtable;       /* +0x00: 0x105ab8ac (derives cls_1059e4e0) */
  uint32_t flash_dev;    /* +0x04: flash driver handle (table entry 0xa7) */
  int     *block0;       /* +0x08: master NV settings block (0x10004000 / 0x8001dedc) */
  int     *block1;       /* +0x0c: secondary NV settings block (0x10005000 / 0x8005a2bc) */
  int     *modules[30];  /* +0x10..+0x87: 30 NV module blocks (flash 0x10006000 & 0x107e0000) */
} NvSettingsMgr;

_Static_assert(offsetof(NvSettingsMgr, flash_dev) == 0x04, "NvSettingsMgr.flash_dev");
_Static_assert(offsetof(NvSettingsMgr, block0) == 0x08, "NvSettingsMgr.block0");
_Static_assert(offsetof(NvSettingsMgr, block1) == 0x0c, "NvSettingsMgr.block1");
_Static_assert(offsetof(NvSettingsMgr, modules) == 0x10, "NvSettingsMgr.modules");
_Static_assert(sizeof(NvSettingsMgr) == 0x88, "NvSettingsMgr size");

uint32_t nv_settings_mgr_init(NvSettingsMgr *self);
uint32_t nv_settings_mgr_start(NvSettingsMgr *self);
uint32_t nv_settings_mgr_stop(uint32_t param_1);
NvSettingsMgr *nv_settings_mgr_new(NvSettingsMgr *self);
void nv_settings_mgr_delete(NvSettingsMgr *self, uint flags);
void nv_settings_mgr_reset_all_defaults(NvSettingsMgr *self);
void nv_settings_mgr_load_all(NvSettingsMgr *self);
void nv_settings_mgr_validate_all(NvSettingsMgr *self);
int nv_settings_mgr_save_all(NvSettingsMgr *self);
void nv_settings_mgr_reset_block0(NvSettingsMgr *self);
void nv_settings_mgr_load_block0(NvSettingsMgr *self);
void nv_settings_mgr_validate_block0(NvSettingsMgr *self);
uint32_t nv_settings_mgr_save_block0(NvSettingsMgr *self);
uint32_t nv_settings_mgr_get_block1(NvSettingsMgr *self);
void nv_settings_mgr_reset_block1(NvSettingsMgr *self);
void nv_settings_mgr_load_block1(NvSettingsMgr *self);
void nv_settings_mgr_validate_block1(NvSettingsMgr *self);
uint32_t nv_settings_mgr_save_block1(NvSettingsMgr *self);
uint32_t nv_settings_mgr_get_module(NvSettingsMgr *self, int idx);
void nv_settings_mgr_reset_modules(NvSettingsMgr *self);
void nv_settings_mgr_load_modules(NvSettingsMgr *self);
void nv_settings_mgr_validate_modules(NvSettingsMgr *self);
int nv_settings_mgr_save_modules(NvSettingsMgr *self);
void nv_settings_mgr_apply_module_flags(NvSettingsMgr *self, int flags_buf);
uint32_t nv_settings_mgr_collect_module_status(NvSettingsMgr *self, int out_buf);
int nv_settings_mgr_verify_flash(NvSettingsMgr *self);
uint32_t nv_settings_mgr_set_block0(NvSettingsMgr *self, int block);
uint32_t nv_settings_mgr_set_block1(NvSettingsMgr *self, int block);
uint32_t nv_settings_mgr_set_module(NvSettingsMgr *self, int idx, int block);
uint32_t nv_settings_mgr_get_block0(NvSettingsMgr *self);

#endif /* NV_SETTINGS_MGR_H */
