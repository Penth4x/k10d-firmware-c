/* @k10d check_setting_0xd2_enabled @ 0x10433d8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

bool check_setting_0xd2_enabled(int param_1)

{
  bool bVar2;
  int iVar1;
  
  bVar2 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar2) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0xd2);
  return iVar1 == 1;
}
