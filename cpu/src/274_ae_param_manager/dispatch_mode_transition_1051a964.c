/* @k10d dispatch_mode_transition_1051a964 @ 0x1051a964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_image_reader_base.h"
#include "exif_photo_info.h"

uint dispatch_mode_transition_1051a964(cls_105d6684 *param_1,int param_2)

{
  int iVar1;
  char cVar2;
  bool bVar3;
  uint uVar4;
  
  param_1->field_0x4 = param_2;
  iVar1 = exif_image_reader_base_is_ready((ExifImageReaderBase *)(uintptr_t)((int)(param_1)));
  uVar4 = 0;
  if (iVar1 != 0) {
    iVar1 = *(int *)(param_1->field_0x4 + 4);
    param_1->field_0x54 = iVar1;
    switch(iVar1) {
    case 0:
    case 1:
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        uVar4 = exif_image_reader_base_read_direct((ExifImageReaderBase *)(uintptr_t)((int)param_1),param_1->field_0x54);
      }
      break;
    case 2:
    case 3:
      cVar2 = exif_image_rec_is_subimage_valid((ExifImageRecord *)(uintptr_t)param_1->field_0x4,iVar1);
      if (cVar2 != '\0') {
        bVar3 = exif_image_reader_base_read_chunked((ExifImageReaderBase *)(uintptr_t)((int *)param_1),param_1->field_0x54);
        uVar4 = (uint)bVar3;
      }
      break;
    case -2:
    case -1:
      iVar1 = cls_105b9724_new((cls_105b9724 *)0x0);
      uVar4 = initialize_object_from_source_1051ac4e((int)param_1,iVar1);
      (((vtbl_entry*)(param_1->field_0x10))[7].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[7].adj,iVar1);
    default:
      break;
    }
  }
  return uVar4;
}
