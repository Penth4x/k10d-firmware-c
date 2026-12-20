/* @k10d exif_image_reader_base_read_direct @ 0x1049a3d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Invokes two virtual methods on an object referenced by param_1, passing results from
 *   helper functions as arguments.
 * summary:
 *   The function dereferences a pointer at param_1+4 and calls exif_image_rec_get_subimage
 *   and exif_image_rec_get_subimage_size with param_2. It then performs two virtual
 *   calls on the object at param_1+8: first via vtable slot 6 (offset 0x34), and if the
 *   result is non-zero, via vtable slot 4 (offset 0x24). The return value is the result of
 *   the second virtual call or zero if the first failed. The specific subsystem or role is
 *   not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

uint32_t exif_image_reader_base_read_direct(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  
  uVar4 = *(uint32_t *)**(uint32_t **)(param_1 + 4);
  iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)*(uint32_t **)(param_1 + 4),param_2);
  uVar5 = *(uint32_t *)(iVar1 + 0x30);
  uVar3 = *(uint32_t *)((int)*(void **)(param_1 + 4) + 8);
  uVar2 = exif_image_rec_get_subimage_size((ExifImageRecord *)*(void **)(param_1 + 4),param_2);
  iVar1 = **(int **)(param_1 + 8);
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[6].adj,uVar4,uVar5,0);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = **(int **)(param_1 + 8);
    uVar2 = (((vtbl_entry*)(iVar1))[4].fn)
                      ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[4].adj,uVar4,uVar3,uVar2
                      );
  }
  return uVar2;
}
