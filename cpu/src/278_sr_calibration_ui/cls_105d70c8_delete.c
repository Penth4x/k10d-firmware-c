/* @k10d cls_105d70c8_delete @ 0x105202ca
 * name: verified (structural evidence: stores vtable 0x105d70c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d70c8 (vtable 0x105d70c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d70c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_base.h"

void cls_105d70c8_delete(cls_105d70c8 *param_1,uint param_2)

{
  if (param_1 != (cls_105d70c8 *)0x0) {
    param_1->field_0x0 = 0x105d70c8/*ROM*/;
    clear_member_at_offset_four(param_1);
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
