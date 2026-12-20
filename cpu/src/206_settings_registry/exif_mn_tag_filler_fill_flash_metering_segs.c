/* @k10d call_virtual_method_and_pass_result @ 0x104a5fd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_flash_metering_segs(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x2c);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x10);
  return;
}
