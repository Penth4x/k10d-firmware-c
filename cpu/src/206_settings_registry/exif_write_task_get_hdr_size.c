/* @k10d exif_write_task_get_hdr_size @ 0x104a2e5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_write_task_get_hdr_size(uint32_t param_x0, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = exif_write_task_get_packer(param_x0, param_x1);
  (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[7].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[7].adj);
  return;
}
