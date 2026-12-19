/* @k10d cls_105b572c_delete @ 0x1049a640
 * name: verified (structural evidence: stores vtable 0x105b572c to *this; heap_free(this) under (param_2 & 1))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b572c (vtable 0x105b572c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b572c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

void cls_105b572c_delete(cls_105b572c *param_1,uint param_2)

{
  uint32_t *puVar1;
  uint32_t auStack_14[2];
  
  puVar1 = (uint32_t *)auStack_14;
  if (param_1 != (cls_105b572c *)0x0) {
    param_1->field_0x1b4 = 0x105b572c/*ROM*/;
    exif_photo_info_delete((ExifPhotoInfo *)&param_1->field_0xf4,2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown(0x14 + (uint32_t)param_1,0x4,0x38,(void *)free_heap_if_flag_set_1049a5b6,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
