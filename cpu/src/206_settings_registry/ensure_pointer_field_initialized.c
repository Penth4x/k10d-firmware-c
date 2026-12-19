/* @k10d ensure_pointer_field_initialized @ 0x104a795c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ensure_pointer_field_initialized(int param_1)

{
  uint32_t uVar1;
  
  if (*(int *)(param_1 + 4) == 0) {
    uVar1 = exif_file_mgr_get_task((int *)(uint32_t)exif_file_mgr_get_instance());
    *(uint32_t *)(param_1 + 4) = uVar1;
  }
  return;
}
