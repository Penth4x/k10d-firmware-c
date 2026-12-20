/* @k10d get_setting_0xce_with_refresh @ 0x1039d44e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if a validity check passes, then returns the value
 *   of setting 0xce.
 * summary:
 *   The function takes a pointer to a settings object. It first calls an unknown function
 *   (camera_settings_store_is_dirty) on the object; if that returns true, it calls
 *   settings_refresh_working_copy to update the local copy of the settings. Finally, it
 *   retrieves and returns the value of setting ID 0xce using setting_get.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

uint32_t get_setting_0xce_with_refresh(int *param_1)

{
  bool bVar2;
  uint32_t uVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)*param_1));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)*param_1));
  }
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*param_1),0xce);
  return uVar1;
}
