/* @k10d invoke_virtual_method_on_object_10532b3e @ 0x10532b3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void invoke_virtual_method_on_object_10532b3e(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x4b0);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}
