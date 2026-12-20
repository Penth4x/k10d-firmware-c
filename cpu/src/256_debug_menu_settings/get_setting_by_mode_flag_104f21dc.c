/* @k10d get_setting_by_mode_flag_104f21dc @ 0x104f21dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

uint32_t get_setting_by_mode_flag_104f21dc(int param_1)

{
  int extraout_r4;
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  extraout_r4 = read_setting_by_mode_flag(param_1);
  iVar3 = 0;
  if (extraout_r4 == 1) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x56;
      goto LAB_104f2226;
    }
    uVar1 = check_object_property_43(param_1);
    if (uVar1 != 0) {
      iVar3 = 0x166;
      goto LAB_104f2226;
    }
  }
  if (extraout_r4 == 0) {
    uVar1 = check_object_property_43(param_1);
    if (uVar1 == 0) {
      iVar3 = 0x59;
    }
    else {
      uVar1 = check_object_property_43(param_1);
      if (uVar1 != 0) {
        iVar3 = 0x169;
      }
    }
  }
LAB_104f2226:
  uVar2 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),iVar3);
  return uVar2;
}
