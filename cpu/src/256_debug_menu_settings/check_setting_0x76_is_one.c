/* @k10d check_setting_0x76_is_one @ 0x104f18ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

bool check_setting_0x76_is_one(int param_1)

{
  int iVar1;
  
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0x76);
  return iVar1 == 1;
}
