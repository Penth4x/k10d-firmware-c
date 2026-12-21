/* @k10d cls_105d7078_delete @ 0x10520008
 * name: verified (structural evidence: stores vtable 0x105d7078 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7078 (vtable 0x105d7078): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7078 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"

void cls_105d7078_delete(cls_105d7078 *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_1 != (cls_105d7078 *)0x0) {
    param_1->field_0x0 = 0x105d7078/*ROM*/;
    param_1->field_0xc = 0;
    iVar2 = 1;
    iVar1 = 0x18;
    do {
      destroy_object_members_10520720((int *)(*(uint32_t *)(param_1->field_0x8 + iVar1)),(uint)(3));
      *(uint32_t *)(param_1->field_0x8 + iVar1) = 0;
      destroy_object_members_10520720((int *)(*(uint32_t *)(param_1->field_0x8 + iVar1 + -4)),(uint)(3));
      *(uint32_t *)(param_1->field_0x8 + iVar1 + -4) = 0;
      destroy_object_members_10520720((int *)(*(uint32_t *)(param_1->field_0x8 + iVar1 + -8)),(uint)(3));
      *(uint32_t *)(param_1->field_0x8 + iVar1 + -8) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + -0xc;
    } while (-1 < iVar2);
    destroy_object_members_10520720((int *)(*(uint32_t *)(param_1->field_0x8 + iVar1)),(uint)(3));
    *(uint32_t *)(param_1->field_0x8 + iVar1) = 0;
    heap_free_2((cls_105c0074 *)param_1->field_0x8);
    param_1->field_0x8 = 0;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x4)),(uint)(3));
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
