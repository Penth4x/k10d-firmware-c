/* @k10d raw_tiff_reader_delete @ 0x10499a9a
 * name: verified (structural evidence: stores vtable 0x105b5694 to *this; heap_free(this) under (param_2 & 1))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5694 (vtable 0x105b5694): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5694 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void raw_tiff_reader_delete(cls_105b5694 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5694 *)0x0) {
    param_1->field_0x10 = 0x105b5694/*ROM*/;
    destroy_and_free_object(&param_1->field_0x3c,2);
    cls_105d677c_delete((cls_105d677c *)&param_1->field_0x14,2);
    exif_image_reader_base_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
