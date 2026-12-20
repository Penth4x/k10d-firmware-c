/* @k10d cls_105b6aa0_new @ 0x104a910e
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b6aa0; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6aa0 (vtable 0x105b6aa0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b6aa0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b6aa0 * exif_makernote_wrapper_new(cls_105b6aa0 *param_1,uint8_t param_2)

{
  if ((param_1 != (cls_105b6aa0 *)0x0) ||
     (param_1 = (cls_105b6aa0 *)heap_alloc((void *)0x10), param_1 != (cls_105b6aa0 *)0x0)) {
    cls_105fa798_new((cls_105fa798 *)param_1);
    param_1->field_0x0 = 0x105b6aa0/*ROM*/;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    param_1->field_0xc = param_2;
  }
  return param_1;
}
