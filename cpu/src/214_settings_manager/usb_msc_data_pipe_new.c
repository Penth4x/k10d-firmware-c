/* @k10d cls_105b7f38_new @ 0x104b2a86
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b7f38; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7f38 (vtable 0x105b7f38, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b7f38; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"

cls_105b7f08 * usb_msc_data_pipe_new(cls_105b7f38 *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  if ((param_1 != (cls_105b7f38 *)0x0) ||
     (param_1 = (cls_105b7f38 *)heap_alloc((void *)0x1c), (cls_105b7f08 *)param_1 != (cls_105b7f08 *)0x0)) {
    usb_ep_pipe_base_new((cls_105b7f08 *)param_1);
    ((cls_105b7f08 *)param_1)->field_0x0 = 0x105b7f38/*ROM*/;
    ((cls_105b7f08 *)param_1)->field1_0x4 = 0;
    ((cls_105b7f08 *)param_1)->field2_0x8 = 0;
    uVar1 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    ((cls_105b7f08 *)param_1)->field3_0xc = uVar1;
    iVar2 = usb_buf_div_pow2(0x200,4,1);
    uVar1 = heap_alloc_2(iVar2 << 2);
    ((cls_105b7f08 *)param_1)->field4_0x10 = uVar1;
    ((cls_105b7f08 *)param_1)->field5_0x14 = 0;
    ((cls_105b7f08 *)param_1)->field6_0x18 = 0;
  }
  return (cls_105b7f08 *)param_1;
}
