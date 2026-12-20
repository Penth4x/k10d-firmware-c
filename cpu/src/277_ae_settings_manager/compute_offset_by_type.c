/* @k10d compute_offset_by_type @ 0x1051dda2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 277_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

bool compute_offset_by_type(uint32_t param_1,int param_2,void *param_3,int param_4)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  if (*(short *)((int)param_3 + 2) == 4) {
    uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_3),0);
  }
  else if (*(short *)((int)param_3 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)((int)param_3),0);
    uVar1 = (uint)uVar2;
  }
  *(uint *)(param_2 + 0x30) = param_4 + uVar1;
  return uVar1 != 0;
}
