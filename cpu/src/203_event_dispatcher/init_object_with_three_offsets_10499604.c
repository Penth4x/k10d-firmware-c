/* @k10d init_object_with_three_offsets_10499604 @ 0x10499604
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Populates fields 2-5 of an object from a base pointer and three calls to
 *   exif_image_rec_get_subimage.
 * summary:
 *   Checks if the first field of the object is non-null. If so, it sets field 2 to the base
 *   pointer plus 0xf4, and then calls exif_image_rec_get_subimage with the base pointer and
 *   indices 2, 0, and 3, storing the results in fields 3, 4, and 5 respectively. Returns
 *   true if the initial pointer was non-null. The specific role of
 *   exif_image_rec_get_subimage is unknown, so the subsystem is not identifiable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

bool init_object_with_three_offsets_10499604(cls_105b5668 *param_1)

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
