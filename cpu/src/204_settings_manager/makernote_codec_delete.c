/* @k10d makernote_codec_delete @ 0x1049b3d8
 * name: verified (structural evidence: stores vtable 0x105b5814 to *this; heap_free(this) under (param_2 & 1))
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5814 (vtable 0x105b5814): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5814 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void makernote_codec_delete(cls_105b5814 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5814 *)0x0) {
    param_1->field_0x0 = 0x105b5814/*ROM*/;
    free_heap_if_flagged_1049a016(&param_1->field_0x4,2);
    makernote_codec_base_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
