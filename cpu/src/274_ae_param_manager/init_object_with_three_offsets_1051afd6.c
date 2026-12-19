/* @k10d init_object_with_three_offsets_1051afd6 @ 0x1051afd6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Populates fields 2-5 of a struct using a base pointer and three calls to
 *   exif_image_rec_get_subimage.
 * summary:
 *   Checks if the first field of the input struct is non-null. If so, it sets field 2 to
 *   the base pointer plus 0xf4, then calls exif_image_rec_get_subimage with the base
 *   pointer and indices 2, 0, and 3, storing the results in fields 3, 4, and 5
 *   respectively. Returns true if the initial pointer was non-null. The specific role of
 *   exif_image_rec_get_subimage is unknown, so the operation is described mechanically as
 *   initializing struct fields based on a base pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

bool init_object_with_three_offsets_1051afd6(cls_105d66dc *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1->field_0x0;
  if (iVar1 != 0) {
    param_1->field_0x8 = iVar1 + 0xf4;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)iVar1,2);
    param_1->field_0xc = iVar2;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)param_1->field_0x0,0);
    param_1->field_0x10 = iVar2;
    iVar2 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)(uintptr_t)param_1->field_0x0,3);
    param_1->field_0x14 = iVar2;
  }
  return iVar1 != 0;
}
