/* @k10d invoke_virtual_and_clear_slots @ 0x104a5abc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_camera_temp(int param_1,int param_2)

{
  uint8_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x20);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar2))[2].adj,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,0);
  return;
}
