/* ---------------------------------------------------------------------------
 * nv_settings_subsystem.h — NvSettingsSubsystem (vtable 0x105ab8d4, 0x08 bytes, singleton 0x800488fc: owns NvSettingsMgr & registers 32 static NV blocks), 7 functions (Unit 177 settings/NV/console)
 * --------------------------------------------------------------------------- */
#ifndef NV_SETTINGS_SUBSYSTEM_H
#define NV_SETTINGS_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "nv_settings_mgr.h"

typedef struct NvSettingsSubsystem {
  uint32_t       vtable;  /* +0x00: &DAT_105ab8d4 (derives cls_1059e380) */
  NvSettingsMgr *mgr;     /* +0x04: owned NvSettingsMgr instance */
} NvSettingsSubsystem;

_Static_assert(offsetof(NvSettingsSubsystem, mgr) == 0x04, "NvSettingsSubsystem.mgr");
_Static_assert(sizeof(NvSettingsSubsystem) == 0x08, "NvSettingsSubsystem size");

uint32_t nv_settings_subsystem_get_instance(void);
uint32_t nv_settings_subsystem_init(NvSettingsSubsystem *self);
uint32_t nv_settings_subsystem_start(NvSettingsSubsystem *self);
void nv_settings_subsystem_stop(NvSettingsSubsystem *self);
NvSettingsSubsystem *nv_settings_subsystem_new(NvSettingsSubsystem *self);
void nv_settings_subsystem_delete(NvSettingsSubsystem *self, uint flags);
void nv_settings_subsystem_init_blocks(void);

#endif /* NV_SETTINGS_SUBSYSTEM_H */
