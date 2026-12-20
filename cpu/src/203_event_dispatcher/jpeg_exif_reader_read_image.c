/* @k10d jpeg_exif_reader_read_image @ 0x1049902a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Stores an event ID in a struct and dispatches to a handler based on the event type
 *   value.
 * summary:
 *   The function writes param_2 to offset 4 of the struct pointed to by param_1. It reads a
 *   type field from the object at param_1[1]+4 and branches on its value. For types -2/-1
 *   it allocates an object and calls a virtual method; for types 0/1 and 2 it calls
 *   specific handlers (exif_image_reader_base_read_direct or exif_image_reader_base_read_chunked)
 *   after a check via exif_image_rec_is_subimage_valid. Returns a status code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

uint jpeg_exif_reader_read_image(cls_105b5628 *param_1,int param_2)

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
    param_1->field_0x50 = iVar1;
    if ((iVar1 == -2) || (iVar1 == -1)) {
      iVar1 = cls_105b9724_new((cls_105b9724 *)0x0);
      uVar4 = jpeg_exif_reader_parse_app1((int)param_1,iVar1);
      (((vtbl_entry*)(param_1->field_0x10))[7].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[7].adj,iVar1);
    }
    else if ((iVar1 == 0) || (iVar1 == 1)) {
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        uVar4 = exif_image_reader_base_read_direct((int)param_1,param_1->field_0x50);
      }
    }
    else if (iVar1 == 2) {
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,2);
      if (cVar2 != '\0') {
        bVar3 = exif_image_reader_base_read_chunked((int *)param_1,param_1->field_0x50);
        uVar4 = (uint)bVar3;
      }
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}
