/* @k10d get_setting_0x81_with_refresh @ 0x1039d584
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed and returns the value of setting ID 0x81.
 * summary:
 *   The function takes a pointer to a settings object. It calls an unknown function
 *   (camera_settings_store_is_dirty) which likely checks if the settings are dirty or valid.
 *   If that check returns true, it calls settings_refresh_working_copy to update the local
 *   working copy from the master block. Finally, it retrieves and returns the specific
 *   setting with ID 0x81 using setting_get.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

uint32_t get_setting_0x81_with_refresh(int *param_1)

{
  bool bVar2;
  uint32_t uVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)*param_1));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)*param_1));
  }
  uVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*param_1),0x81);
  return uVar1;
}
