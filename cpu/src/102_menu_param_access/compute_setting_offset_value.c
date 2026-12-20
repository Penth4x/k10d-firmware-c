/* @k10d compute_setting_offset_value @ 0x10426740
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 102_menu_param_access (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"

int compute_setting_offset_value(void)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  iVar1 = camera_settings_mgr_get_instance();
  pvVar3 = *(void **)(iVar1 + 8);
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(pvVar3));
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar3),0x52);
  iVar2 = setting_get((CameraSettingsStore *)(uintptr_t)((int)pvVar3),0x53);
  return *(int *)(DAT_1059e014/*ROM*/ + (2 - iVar2) * 4 + iVar1 * 0xc) + -63000;
}
