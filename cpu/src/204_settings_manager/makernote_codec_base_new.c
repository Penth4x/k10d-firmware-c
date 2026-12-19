/* @k10d makernote_codec_base_new @ 0x1049b34c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b57f4; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b57f4 (vtable 0x105b57f4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b57f4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void makernote_codec_base_new(cls_105b57f4 *param_1)

{
  if ((param_1 != (cls_105b57f4 *)0x0) ||
     (param_1 = (cls_105b57f4 *)heap_alloc((void *)4), param_1 != (cls_105b57f4 *)0x0)) {
    param_1->field_0x0 = 0x105b57f4/*ROM*/;
  }
  return;
}
