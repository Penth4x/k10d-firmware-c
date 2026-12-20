/* @k10d ensure_subobject_initialized @ 0x104a7934
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_write_subsystem.h"

void exif_service_client_ensure_write_task(int param_1)

{
  uint32_t uVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    uVar1 = (uint32_t)(uintptr_t)exif_write_subsystem_ensure_ready(exif_write_subsystem_get_instance());
    *(uint32_t *)(param_1 + 8) = uVar1;
  }
  return;
}
