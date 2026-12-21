/* @k10d cls_105d70a0_new @ 0x10520196
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105d70a0; returns param_1)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d70a0 (vtable 0x105d70a0, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105d70a0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"

cls_105b7ee0 * cls_105d70a0_new(cls_105d70a0 *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105d70a0 *)0x0) ||
     (param_1 = (cls_105d70a0 *)heap_alloc((void *)0x14), param_1 != (cls_105d70a0 *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105d70a0/*ROM*/;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    uVar1 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    param_1->field_0x10 = uVar1;
    param_1->field_0xc = (uintptr_t)(&param_1->field_0x8);
  }
  return (param_1 != (cls_105d70a0 *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}
