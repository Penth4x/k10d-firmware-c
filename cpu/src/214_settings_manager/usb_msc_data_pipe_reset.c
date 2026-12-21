/* @k10d query_child_state_flag @ 0x104b2b4a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets a field and queries a child object's virtual method to return a boolean status.
 * summary:
 *   The function first calls an external routine at 0x104ad2d4 with the value at offset 0xc
 *   of the object. It then clears the field at offset 0x18. It retrieves a pointer from
 *   offset 8; if null, it returns 1. Otherwise, it invokes virtual slot 3 (offset 0x1c) on
 *   the child object with an argument of 0 and returns 1 if the result's least significant
 *   bit is clear, or 0 if set.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

uint32_t usb_msc_data_pipe_reset(cls_105b7f38 *param_1)

{
  int *piVar1;
  uint uVar2;
  uint32_t uVar3;
  
  usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0xc)),0,0,0);
  param_1->field_0x18 = 0;
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 == (int *)0x0) {
    uVar3 = 1;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0);
    uVar3 = 1;
    if ((uVar2 & 1) == 0) {
      uVar3 = 0;
    }
  }
  return uVar3;
}
