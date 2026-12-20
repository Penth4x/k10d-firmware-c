/* ---------------------------------------------------------------------------
 * camera_settings_mgr.h — CameraSettingsMgr (vtable 0x105ab92c, 0x28 bytes, singleton 0x80048908: owns 8 CameraSettingsStore instances + brand check), 6 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef CAMERA_SETTINGS_MGR_H
#define CAMERA_SETTINGS_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t camera_settings_mgr_get_instance(void);
void camera_settings_mgr_init(void *param_1);
uint32_t camera_settings_mgr_start(cls_105ab92c *param_1);
void camera_settings_mgr_stop(cls_105ab92c *param_1);
cls_1059e380 * camera_settings_mgr_new(cls_105ab92c *obj);
void camera_settings_mgr_delete(cls_105ab92c *param_1,uint param_2);

#endif /* CAMERA_SETTINGS_MGR_H */
