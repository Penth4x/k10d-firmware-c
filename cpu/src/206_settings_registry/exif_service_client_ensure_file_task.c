/* @k10d ensure_pointer_field_initialized @ 0x104a795c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_file_mgr.h"

void exif_service_client_ensure_file_task(int param_1)

{
  uint32_t uVar1;
  
  if (*(int *)(param_1 + 4) == 0) {
    uVar1 = (uint32_t)(uintptr_t)exif_file_mgr_get_task(exif_file_mgr_get_instance());
    *(uint32_t *)(param_1 + 4) = uVar1;
  }
  return;
}
