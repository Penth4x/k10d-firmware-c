/* @k10d check_and_refresh_setting_0x80 @ 0x1039d0c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 040_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

bool check_and_refresh_setting_0x80(int *param_1)

{
  bool bVar2;
  int iVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)((void *)*param_1));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((void *)*param_1));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*param_1),0x80);
  return iVar1 != 0;
}
