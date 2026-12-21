/* @k10d cls_105d70a0_delete @ 0x105201ea
 * name: verified (structural evidence: stores vtable 0x105d70a0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d70a0 (vtable 0x105d70a0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d70a0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"

void cls_105d70a0_delete(cls_105d70a0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d70a0 *)0x0) {
    param_1->field_0x0 = 0x105d70a0/*ROM*/;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((void *)param_1->field_0x10),3);
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
