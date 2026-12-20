/* @k10d init_object_with_three_refs_104a2d04 @ 0x104a2d04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_packer_base.h"

uint32_t init_object_with_three_refs_104a2d04(cls_105b63b0 *param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar1;
  
  alloc_pool_and_init_task(&param_1->base_105a2b50.base_105a2c1c,0x15,0x1000,4);
  iVar2 = (int)(exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)0x0)));
  param_1->field_0x3c = iVar2;
  uVar1 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[2].fn)(iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[2].adj,0);
  iVar1 = 1;
  iVar2 = 0;
  do {
    *(int *)((int)&param_1->field_0x24 + iVar2) = param_1->field_0x3c;
    *(int *)((int)&param_1->field_0x28 + iVar2) = param_1->field_0x3c;
    *(int *)((int)&param_1->field_0x2c + iVar2) = param_1->field_0x3c;
    iVar1 = iVar1 + -1;
    iVar2 = iVar2 + 0xc;
  } while (-1 < iVar1);
  return uVar1;
}
