/* @k10d cls_105b6554_delete @ 0x104a3844
 * name: verified (structural evidence: stores vtable 0x105b6554 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6554 (vtable 0x105b6554): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6554 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_filler_base.h"

void exif_mn_tag_filler_delete(cls_105b6554 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6554 *)0x0) {
    param_1->field_0x4 = 0x105b6554/*ROM*/;
    exif_tag_filler_base_delete((ExifTagFillerBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
