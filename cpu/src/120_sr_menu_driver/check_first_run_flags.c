/* @k10d check_first_run_flags @ 0x10434090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "display_sync_init_125.h"
#include "camera_settings_store.h"

uint32_t check_first_run_flags(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = camera_settings_store_is_init_magic_08((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)));
  iVar1 = check_and_update_state_flag(param_1,iVar1 == 0);
  if (iVar1 == 0) {
    iVar1 = first_run_flag_a_done((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)));
    if ((iVar1 == 0) || (iVar1 = first_run_flag_b_done((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc))), iVar1 == 0)) {
      uVar2 = 1;
    }
  }
  else {
    camera_settings_store_set_init_magic_08((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0xc)),0);
    uVar2 = 1;
  }
  return uVar2;
}
