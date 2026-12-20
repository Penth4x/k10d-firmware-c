/* ---------------------------------------------------------------------------
 * camera_settings_mgr.h — CameraSettingsMgr (vtable 0x105ab92c, 0x28 bytes, singleton 0x80048908: owns 8 CameraSettingsStore instances + brand check), 6 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef CAMERA_SETTINGS_MGR_H
#define CAMERA_SETTINGS_MGR_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct CameraSettingsMgr {
  uint32_t vtable;       /* +0x00: &DAT_105ab92c (derives cls_1059e380) */
  int     *stores[8];    /* +0x04..+0x23: 8 CameraSettingsStore instances (0x358 B each) */
  int     *extra_store;  /* +0x24: cls_105d6da0 instance (0x1d4 B) */
} CameraSettingsMgr;

_Static_assert(offsetof(CameraSettingsMgr, stores) == 0x04, "CameraSettingsMgr.stores");
_Static_assert(offsetof(CameraSettingsMgr, extra_store) == 0x24, "CameraSettingsMgr.extra_store");
_Static_assert(sizeof(CameraSettingsMgr) == 0x28, "CameraSettingsMgr size");

uint32_t camera_settings_mgr_get_instance(void);
void camera_settings_mgr_init(CameraSettingsMgr *self);
uint32_t camera_settings_mgr_start(CameraSettingsMgr *self);
void camera_settings_mgr_stop(CameraSettingsMgr *self);
CameraSettingsMgr *camera_settings_mgr_new(CameraSettingsMgr *self);
void camera_settings_mgr_delete(CameraSettingsMgr *self, uint flags);

#endif /* CAMERA_SETTINGS_MGR_H */
