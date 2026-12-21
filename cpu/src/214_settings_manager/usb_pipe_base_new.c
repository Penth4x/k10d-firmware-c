/* @k10d cls_105b7ee0_new @ 0x104b2832
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b7ee0; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7ee0 (vtable 0x105b7ee0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b7ee0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_pipe_base_new(cls_105b7ee0 *param_1)

{
  if ((param_1 != (cls_105b7ee0 *)0x0) ||
     (param_1 = (cls_105b7ee0 *)heap_alloc((void *)4), param_1 != (cls_105b7ee0 *)0x0)) {
    param_1->field_0x0 = 0x105b7ee0/*ROM*/;
  }
  return;
}
