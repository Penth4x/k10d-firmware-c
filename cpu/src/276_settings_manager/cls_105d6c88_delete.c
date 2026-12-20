/* @k10d cls_105d6c88_delete @ 0x1051cdc8
 * name: verified (structural evidence: stores vtable 0x105d6c88 to *this; heap_free(this) under (param_2 & 1))
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d6c88 (vtable 0x105d6c88): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d6c88 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_ifd_tag_filler_base.h"

void cls_105d6c88_delete(cls_105d6c88 *param_1,uint param_2)

{
  if (param_1 != (cls_105d6c88 *)0x0) {
    param_1->field_0x4 = 0x105d6c88/*ROM*/;
    exif_ifd_tag_filler_base_delete((ExifIfdTagFillerBase *)(uintptr_t)((cls_105b6174 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
