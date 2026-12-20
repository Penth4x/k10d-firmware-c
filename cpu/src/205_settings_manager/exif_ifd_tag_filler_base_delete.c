/* @k10d exif_ifd_tag_filler_base_delete @ 0x104a1960
 * name: verified (structural evidence: stores vtable 0x105b6174 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6174 (vtable 0x105b6174): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6174 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_ifd_tag_filler_base_delete(cls_105b6174 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6174 *)0x0) {
    param_1->field_0x4 = 0x105b6174/*ROM*/;
    exif_tag_filler_base_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
