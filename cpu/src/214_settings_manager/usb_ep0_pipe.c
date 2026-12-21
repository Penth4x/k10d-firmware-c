#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep_pipe_base.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "usb_ep0_pipe.h"

/* @k10d cls_105b7f20_new @ 0x104b28b2
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105b7f20; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7f20 (vtable 0x105b7f20, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105b7f20; returns param_1
 * @end */
cls_105b7f08 * usb_ep0_pipe_new(cls_105b7f20 *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((param_1 != (cls_105b7f20 *)0x0) ||
     (param_1 = (cls_105b7f20 *)heap_alloc((void *)0x14), (cls_105b7f08 *)param_1 != (cls_105b7f08 *)0x0)) {
    usb_ep_pipe_base_new((cls_105b7f08 *)param_1);
    ((cls_105b7f08 *)param_1)->field_0x0 = 0x105b7f20/*ROM*/;
    ((cls_105b7f08 *)param_1)->field1_0x4 = 0;
    ((cls_105b7f08 *)param_1)->field2_0x8 = 0;
    iVar1 = usb_buf_div_pow2(param_2,4,1);
    uVar2 = heap_alloc_2(iVar1 << 2);
    ((cls_105b7f08 *)param_1)->field3_0xc = uVar2;
    uVar2 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    ((cls_105b7f08 *)param_1)->field4_0x10 = uVar2;
    usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(uVar2)),((cls_105b7f08 *)param_1)->field3_0xc,param_2,0);
    usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((uint32_t *)(((cls_105b7f08 *)param_1)->field4_0x10)),(int)(1));
  }
  return (cls_105b7f08 *)param_1;
}

/* @k10d cls_105b7f20_delete @ 0x104b293a
 * name: verified (structural evidence: stores vtable 0x105b7f20 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7f20 (vtable 0x105b7f20): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7f20 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_ep0_pipe_delete(cls_105b7f20 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7f20 *)0x0) {
    param_1->field_0x0 = 0x105b7f20/*ROM*/;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x10)),(uint)(3));
    heap_free_2((cls_105c0074 *)param_1->field_0xc);
    usb_ep_pipe_base_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d query_child_flag_zero @ 0x104b298a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on a sub-object then virtually queries slot 2 of a child pointer with
 *   arg 0, returning 1 if the result's low bit is clear.
 * summary:
 *   First calls clear_two_fields_and_reset with the field at offset 0x10 and constant 1.
 *   Then reads the child pointer at offset 8; if non-null, performs a virtual call to slot
 *   2 (vtable offset 0x1c) with a this-adjustment from offset 0x18 and argument 0. Returns
 *   1 if the call's low bit is 0, otherwise 0; returns 1 if the child pointer is null. The
 *   callee clear_two_fields_and_reset is unnamed, so the subsystem role is not
 *   determinable.
 * @end */
uint32_t usb_ep0_pipe_reset(cls_105b7f20 *param_1)

{
  int *piVar1;
  uint uVar2;
  uint32_t uVar3;
  
  usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((void*)(param_1->field_0x10)),1);
  piVar1 = (int *)param_1->field_0x8;
  uVar3 = 1;
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0);
    uVar3 = 1;
    if ((uVar2 & 1) == 0) {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d FUN_104b29ce @ 0x104b29ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after query_child_flag_zero 0x104b298a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_ep0_pipe_set_ep(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 8) = param_2;
  }
  return param_2 != 0;
}

/* @k10d FUN_104b29de @ 0x104b29de
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
bool usb_ep0_pipe_set_cb(int param_1,int param_2)

{
  if (param_2 != 0) {
    *(int *)(param_1 + 4) = param_2;
  }
  return param_2 != 0;
}

/* @k10d invoke_virtual_slot_two_and_notify @ 0x104b29ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on the object if a pointer field is set, then calls virtual slot 6
 *   on the pointed-to object with a flag and parameter.
 * summary:
 *   Checks if param_1[2] is non-null. If so, invokes virtual slot 2 (offset 0x14) on the
 *   object pointed to by param_1. If that call returns non-zero, it dereferences param_1[2]
 *   to get a second object and invokes virtual slot 6 (offset 0x34) on it, passing the
 *   adjusted pointer, the constant 1, and param_1[4]. Returns 1 if the second call was
 *   made, 0 otherwise.
 * @end */
uint32_t usb_ep0_pipe_send_status(int *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if ((param_1[2] != 0) &&
     (iVar1 = (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1),
     iVar1 != 0)) {
    iVar1 = *(int *)param_1[2];
    (((vtbl_entry*)(iVar1))[6].fn)(param_1[2] + (int)((vtbl_entry*)(iVar1))[6].adj,1,param_1[4]);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d invoke_virtual_slot_7_104b2a3a @ 0x104b2a3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ep0_pipe_stall(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
  }
  return piVar1 != (int *)0x0;
}

/* @k10d invoke_virtual_slot_9_104b2a60 @ 0x104b2a60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ep0_pipe_clear_stall(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
  }
  return piVar1 != (int *)0x0;
}
