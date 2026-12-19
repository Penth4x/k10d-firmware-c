/* @k10d makernote_codec_new @ 0x1049b38c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b5814; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5814 (vtable 0x105b5814, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b5814; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b5814 * makernote_codec_new(cls_105b5814 *param_1)

{
  if ((param_1 != (cls_105b5814 *)0x0) ||
     (param_1 = (cls_105b5814 *)heap_alloc((void *)0x10), param_1 != (cls_105b5814 *)0x0)) {
    makernote_codec_base_new((cls_105b57f4 *)param_1);
    param_1->field_0x0 = 0x105b5814/*ROM*/;
    alloc_and_zero_byte((void *)&param_1->field_0x4);
    param_1->field_0x8 = 0;
    param_1->field_0xc = 1;
  }
  return param_1;
}
