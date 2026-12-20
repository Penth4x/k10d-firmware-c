/* @k10d reset_settings_subblocks @ 0x10434912
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy if needed, then calls three reset functions for two
 *   parameter sets.
 * summary:
 *   The function takes an object pointer, dereferences the pointer at offset 0xc to get a
 *   settings object. It calls camera_settings_store_is_dirty to check a condition; if true,
 *   it calls settings_refresh_working_copy to update the working copy. It then calls
 *   camera_settings_store_set_slot_field_a, camera_settings_store_set_slot_field_b, and
 *   camera_settings_store_set_slot_field_c twice, each time with the settings object and parameters
 *   (0,0) followed by (0,1). This pattern suggests resetting or initializing two distinct
 *   sub-blocks or channels of the settings.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

void reset_settings_subblocks(int param_1)

{
  bool bVar1;
  
  bVar1 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  if (bVar1) {
    settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
  }
  camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,0);
  camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,0);
  camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,0);
  camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,1);
  camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,1);
  camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0,1);
  return;
}
