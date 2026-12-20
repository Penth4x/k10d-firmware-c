/* @k10d set_setting_0x7b @ 0x1039d2a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 040_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"

void set_setting_0x7b(int *param_1,uint32_t param_2)

{
  setting_set((CameraSettingsStore *)(uintptr_t)(*param_1),0x7b,param_2);
  return;
}
