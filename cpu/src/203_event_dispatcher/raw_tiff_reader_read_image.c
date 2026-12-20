/* @k10d raw_tiff_reader_read_image @ 0x10499b02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Stores a mode ID and dispatches to a handler based on the value at offset 4 of the mode
 *   object.
 * summary:
 *   Writes param_2 to param_1[1] and reads a type field from the object pointed to by
 *   param_1[1]. It branches on this type: cases 0/1 call exif_image_rec_is_subimage_valid then
 *   exif_image_reader_base_read_direct; cases 2/3 call exif_image_rec_is_subimage_valid then
 *   exif_image_reader_base_read_chunked; cases -1/-2 allocate a new object via
 *   cls_105b9724_new and invoke a virtual method on param_1[4]. Returns a status or boolean
 *   result.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

uint raw_tiff_reader_read_image(cls_105b5694 *param_1,int param_2)

{
  int iVar1;
  char cVar2;
  bool bVar3;
  uint uVar4;
  
  param_1->field_0x4 = param_2;
  iVar1 = exif_image_reader_base_is_ready((int)(param_1));
  uVar4 = 0;
  if (iVar1 != 0) {
    iVar1 = *(int *)(param_1->field_0x4 + 4);
    param_1->field_0x54 = iVar1;
    switch(iVar1) {
    case 0:
    case 1:
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        uVar4 = exif_image_reader_base_read_direct((int)param_1,param_1->field_0x54);
      }
      break;
    case 2:
    case 3:
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        bVar3 = exif_image_reader_base_read_chunked((int *)param_1,param_1->field_0x54);
        uVar4 = (uint)bVar3;
      }
      break;
    case -2:
    case -1:
      iVar1 = cls_105b9724_new((cls_105b9724 *)0x0);
      uVar4 = raw_tiff_reader_parse_tiff((int)param_1,iVar1);
      (((vtbl_entry*)(param_1->field_0x10))[7].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[7].adj,iVar1);
    default:
      break;
    }
  }
  return uVar4;
}
