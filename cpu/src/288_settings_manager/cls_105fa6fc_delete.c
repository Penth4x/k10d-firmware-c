/* @k10d cls_105fa6fc_delete @ 0x1052cacc
 * name: verified (structural evidence: stores vtable 0x105fa6fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105fa6fc (vtable 0x105fa6fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105fa6fc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"

void cls_105fa6fc_delete(cls_105fa6fc *param_1,uint param_2)

{
  if (param_1 != (cls_105fa6fc *)0x0) {
    param_1->field_0x0 = 0x105fa6fc/*ROM*/;
    reset_two_object_fields(param_1);
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((void *)param_1->field_0x10),3);
    heap_free_2((void *)param_1->field_0xc);
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
