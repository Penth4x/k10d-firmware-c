/* @k10d cls_105fa6fc_new @ 0x1052ca5c
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105fa6fc; returns param_1)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa6fc (vtable 0x105fa6fc, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105fa6fc; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"

cls_105b7ee0 * cls_105fa6fc_new(cls_105fa6fc *param_1)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  
  if ((param_1 != (cls_105fa6fc *)0x0) ||
     (param_1 = (cls_105fa6fc *)heap_alloc((void *)0x18), param_1 != (cls_105fa6fc *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105fa6fc/*ROM*/;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    puVar1 = (uint32_t *)heap_alloc_2(8);
    param_1->field_0xc = (uintptr_t)(puVar1);
    uVar2 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    param_1->field_0x10 = uVar2;
    param_1->field_0x14 = 0;
    usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(uVar2)),param_1->field_0xc,6,0);
  }
  return (param_1 != (cls_105fa6fc *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}
