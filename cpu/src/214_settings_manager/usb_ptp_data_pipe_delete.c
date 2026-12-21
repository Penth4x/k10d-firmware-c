/* @k10d cls_105b7f50_delete @ 0x104b2f04
 * name: verified (structural evidence: stores vtable 0x105b7f50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7f50 (vtable 0x105b7f50): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7f50 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

void usb_ptp_data_pipe_delete(cls_105b7f50 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7f50 *)0x0) {
    param_1->field_0x0 = 0x105b7f50/*ROM*/;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0xc)),(uint)(3));
    usb_ep_pipe_base_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
