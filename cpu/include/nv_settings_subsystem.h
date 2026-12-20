/* ---------------------------------------------------------------------------
 * nv_settings_subsystem.h — NvSettingsSubsystem (vtable 0x105ab8d4, 0x08 bytes, singleton 0x800488fc: owns NvSettingsMgr & registers 32 static NV blocks), 7 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef NV_SETTINGS_SUBSYSTEM_H
#define NV_SETTINGS_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t nv_settings_subsystem_get_instance(void);
uint32_t nv_settings_subsystem_init(void *param_1);
uint32_t nv_settings_subsystem_start(cls_105ab8d4 *param_1);
void nv_settings_subsystem_stop(cls_105ab8d4 *param_1);
cls_1059e380 * nv_settings_subsystem_new(cls_105ab8d4 *obj);
void nv_settings_subsystem_delete(cls_105ab8d4 *param_1,uint param_2);
void nv_settings_subsystem_init_blocks(void);

#endif /* NV_SETTINGS_SUBSYSTEM_H */
