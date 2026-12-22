/*
 * #214 UsbDescHelpers (38 USB descriptor/device helpers from 278_): clean Phase-A consolidation
 * Consolidated from 278_sr_calibration_ui (38 functions).
 * VA range: 0x1051ff84..0x1052081e.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_desc_helpers.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"
#include "usb_pipe_pair_base.h"
#include "capture_state_mgr_276.h"

/* @k10d cls_105d7078_new @ 0x1051ff84
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d7078; returns param_1)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d7078 (vtable 0x105d7078, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d7078; returns param_1
 * @end */

cls_105b7ee0 * cls_105d7078_new(cls_105d7078 *param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  if ((param_1 != (cls_105d7078 *)0x0) ||
     (param_1 = (cls_105d7078 *)heap_alloc((void *)0x10), param_1 != (cls_105d7078 *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105d7078/*ROM*/;
    uVar3 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    param_1->field_0x4 = uVar3;
    uVar3 = heap_alloc_2(0x1c);
    param_1->field_0x8 = uVar3;
    param_1->field_0xc = (uintptr_t)((uint32_t *)0x0);
    iVar2 = 1;
    iVar1 = 0;
    do {
      *(uint32_t *)(param_1->field_0x8 + iVar1) = 0;
      *(uint32_t *)(param_1->field_0x8 + iVar1 + 4) = 0;
      *(uint32_t *)(param_1->field_0x8 + iVar1 + 8) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0xc;
    } while (-1 < iVar2);
    *(uint32_t *)(param_1->field_0x8 + iVar1) = 0;
  }
  return (param_1 != (cls_105d7078 *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}

/* @k10d cls_105d7078_delete @ 0x10520008
 * name: verified (structural evidence: stores vtable 0x105d7078 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7078 (vtable 0x105d7078): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7078 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline)) void cls_105d7078_delete(cls_105d7078 *param_1,uint param_2)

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

/* @k10d reset_field_and_call_helper_105200da @ 0x105200da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

void reset_field_and_call_helper_105200da(cls_105d7078 *param_1)

{
  param_1->field_0xc = 0;
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x4)), (uint32_t)(0), (uint32_t)(0), (uint8_t)(0));
  return;
}

/* @k10d dispatch_virtual_slot_3 @ 0x105200f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Performs a virtual call to slot 3 of an object stored in a struct member.
 * summary:
 *   The function reads a pointer from offset 0xc of the input struct, retrieves the vtable,
 *   and calls the method at offset 0x44 (slot 3) with a this-adjustment from offset 0x40.
 *   It passes a flag (uVar2) and a value from offset 0x04 as arguments. Prior to the call,
 *   it may invoke an external function at 0x104ad2ea if a specific condition involving a
 *   lookup table is met.
 * @end */

void dispatch_virtual_slot_3(cls_105d7078 *param_1,uint param_2,uint32_t param_3,uint param_4,
                 uint32_t param_5)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  int iVar3;
  
  puVar1 = (uint32_t *)
           FUN_1052081e
                     ((int *)*(uint32_t *)
                       (param_1->field_0x8 + (((int)(param_2 & 0xff00) >> 8) - 1U & 0xff) * 4),
                      param_2 & 0xff, (uint)param_3);   /* stock: r6 untouched = param_3 */
  uVar2 = 0;
  param_1->field_0xc = param_5;
  if (puVar1 != (uint32_t *)0x0) {
    if ((int)(uint)*(byte *)(puVar1 + 1) < (int)param_4) {
      param_4 = (uint)*(byte *)(puVar1 + 1);
    }
    uVar2 = 1;
    usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x4)), (uint32_t)(*puVar1), (uint32_t)(param_4), (uint8_t)(0));
  }
  iVar3 = *(int *)param_1->field_0xc;
  (((vtbl_entry*)(iVar3))[8].fn)
            ((int)param_1->field_0xc + (int)((vtbl_entry*)(iVar3))[8].adj,uVar2,param_1->field_0x4);
  return;
}

/* @k10d reset_field_and_call_helper_10520170 @ 0x10520170
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

uint32_t reset_field_and_call_helper_10520170(cls_105d7078 *param_1,uint32_t param_2)

{
  param_1->field_0xc = 0;
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x4)), (uint32_t)(0), (uint32_t)(0), (uint8_t)(0));
  return param_2;
}

/* @k10d cls_105d70a0_new @ 0x10520196
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105d70a0; returns param_1)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d70a0 (vtable 0x105d70a0, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105d70a0; returns param_1
 * @end */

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

/* @k10d cls_105d70a0_delete @ 0x105201ea
 * name: verified (structural evidence: stores vtable 0x105d70a0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d70a0 (vtable 0x105d70a0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d70a0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline)) void cls_105d70a0_delete(cls_105d70a0 *param_1,uint param_2)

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

/* @k10d FUN_10520238 @ 0x10520238
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after cls_105d70a0_delete 0x105201ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10520238(int param_1)

{
  *(uint32_t *)(param_1 + 4) = 0;
  return;
}

/* @k10d invoke_virtual_method_on_object_10520240 @ 0x10520240
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

__attribute__((noinline)) void invoke_virtual_method_on_object_10520240(cls_105d70a0 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  int iVar1;
  
  param_1->field_0x4 = param_5;
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x10)), (uint32_t)(&param_1->field_0x8), (uint32_t)(1), (uint8_t)(0));
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[8].fn)
            ((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[8].adj,1,param_1->field_0x10);
  return;
}

/* @k10d FUN_10520286 @ 0x10520286
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after invoke_virtual_method_on_object_10520240 0x10520240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10520286(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = 0;
  return param_2;
}

/* @k10d cls_105d70c8_new @ 0x10520290
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105d70c8; returns param_1)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d70c8 (vtable 0x105d70c8, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105d70c8; returns param_1
 * @end */

cls_105b7ee0 * cls_105d70c8_new(cls_105d70c8 *param_1)

{
  if ((param_1 != (cls_105d70c8 *)0x0) ||
     (param_1 = (cls_105d70c8 *)heap_alloc((void *)8), param_1 != (cls_105d70c8 *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105d70c8/*ROM*/;
    param_1->field_0x4 = 0;
  }
  return (param_1 != (cls_105d70c8 *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}

/* @k10d cls_105d70c8_delete @ 0x105202ca
 * name: verified (structural evidence: stores vtable 0x105d70c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d70c8 (vtable 0x105d70c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d70c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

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

/* @k10d clear_member_at_offset_four @ 0x10520304
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Writes zero to the 4-byte field at offset 4 of the object.
 * summary:
 *   A virtual method (slot 2) of cls_105d70c8 that simply stores 0 into the second word of
 *   the 0x8-byte object. No callees are invoked and no other state is touched. The caller
 *   is the class's deleting destructor, suggesting this slot is used to reset a member
 *   during teardown, but the specific role of that member is not determinable from the code
 *   alone.
 * @end */

__attribute__((noinline)) void clear_member_at_offset_four(cls_105d70c8 *param_1)

{
  param_1->field_0x4 = 0;
  return;
}

/* @k10d virtual_slot3_forward_1052030c @ 0x1052030c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to invoke_virtual_slot_6_and_store_ref and returns.
 * summary:
 *   This is virtual method slot 3 of class cls_105d70c8. It takes param_1 and an implicit
 *   stack value (param_5) and passes both to the single callee
 *   invoke_virtual_slot_6_and_store_ref. No other logic, state mutation, or camera-specific
 *   behavior is visible in this function itself.
 * @end */

__attribute__((noinline)) void virtual_slot3_forward_1052030c(cls_105d70c8 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  
  invoke_virtual_slot_6_and_store_ref((int)(param_1),(int *)(param_5));
  return;
}

/* @k10d FUN_1052031a @ 0x1052031a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after virtual_slot3_forward_1052030c 0x1052030c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052031a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = 0;
  return param_2;
}

/* @k10d invoke_virtual_slot_6_and_store_ref @ 0x10520324
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 6 of the object in param_2 and stores param_2 into param_1+4 if the
 *   return value is not 3.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointed to by param_2,
 *   targeting virtual slot 6 (offset 0x34) with a this-adjustment from the short at offset
 *   0x30. It passes 0 and 0 as the first two arguments. If the return value is not equal to
 *   3, it writes the pointer param_2 into the memory location at param_1 + 4. No other side
 *   effects or callees are observed.
 * @end */

__attribute__((noinline)) void invoke_virtual_slot_6_and_store_ref(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = (((vtbl_entry*)(*param_2))[6].fn)((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,0,0);
  if (iVar1 != 3) {
    *(int **)(param_1 + 4) = param_2;
  }
  return;
}

/* @k10d cls_105d70f0_new @ 0x10520350
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105d70f0; returns param_1)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d70f0 (vtable 0x105d70f0, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105d70f0; returns param_1
 * @end */

cls_105b7ee0 * cls_105d70f0_new(cls_105d70f0 *param_1)

{
  if ((param_1 != (cls_105d70f0 *)0x0) ||
     (param_1 = (cls_105d70f0 *)heap_alloc((void *)8), param_1 != (cls_105d70f0 *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105d70f0/*ROM*/;
    param_1->field_0x4 = 0;
  }
  return (param_1 != (cls_105d70f0 *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}

/* @k10d cls_105d70f0_delete @ 0x1052038a
 * name: verified (structural evidence: stores vtable 0x105d70f0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d70f0 (vtable 0x105d70f0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d70f0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d70f0_delete(cls_105d70f0 *param_1,uint param_2)

{
  if (param_1 != (cls_105d70f0 *)0x0) {
    param_1->field_0x0 = 0x105d70f0/*ROM*/;
    clear_member_at_offset_4(param_1);
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d clear_member_at_offset_4 @ 0x105203c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Sets the 4-byte field at offset 4 of the object to zero.
 * summary:
 *   This is virtual slot 2 of cls_105d70f0. It writes 0 to the second word of the 0x8-byte
 *   object. It is called by the class's deleting destructor, likely as part of member
 *   cleanup before the object is freed. No other callees or side effects are present.
 * @end */

__attribute__((noinline)) void clear_member_at_offset_4(cls_105d70f0 *param_1)

{
  param_1->field_0x4 = 0;
  return;
}

/* @k10d virtual_slot3_forward_105203cc @ 0x105203cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to invoke_virtual_slot_8_and_store_ref and returns.
 * summary:
 *   This is virtual method slot 3 of class cls_105d70f0. It takes param_1 and an implicit
 *   stack value (param_5) and passes both to the single callee
 *   invoke_virtual_slot_8_and_store_ref. No other logic, state changes, or camera-specific
 *   operations are visible in this function itself.
 * @end */

__attribute__((noinline)) void virtual_slot3_forward_105203cc(cls_105d70f0 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  
  invoke_virtual_slot_8_and_store_ref((uint32_t)param_1,(void *)param_5);
  return;
}

/* @k10d FUN_105203da @ 0x105203da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after virtual_slot3_forward_105203cc 0x105203cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_105203da(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = 0;
  return param_2;
}

/* @k10d invoke_virtual_slot_8_and_store_ref @ 0x105203e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 8 of the object in param_2 and stores the object pointer in
 *   param_1+4 if the return value is not 3.
 * summary:
 *   The function performs a virtual call on the object pointed to by param_2, specifically
 *   invoking slot 8 (offset 0x44) with arguments 0 and 0. It checks if the return value is
 *   not equal to 3. If the condition is met, it writes the pointer param_2 into the memory
 *   location at param_1 + 4. No other side effects or callees are observed.
 * @end */

__attribute__((noinline)) void invoke_virtual_slot_8_and_store_ref(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = (((vtbl_entry*)(*param_2))[8].fn)((int)((vtbl_entry*)(*param_2))[8].adj + (int)param_2,0,0);
  if (iVar1 != 3) {
    *(int **)(param_1 + 4) = param_2;
  }
  return;
}

/* @k10d cls_105d7118_new @ 0x10520410
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105d7118; returns param_1)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d7118 (vtable 0x105d7118, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105d7118; returns param_1
 * @end */

cls_105b81b0 * cls_105d7118_new(cls_105d7118 *param_1,int param_2)

{
  if ((param_1 != (cls_105d7118 *)0x0) ||
     (param_1 = (cls_105d7118 *)heap_alloc((void *)0x10), (cls_105b81b0 *)param_1 != (cls_105b81b0 *)0x0)) {
    usb_pipe_pair_base_new((UsbPipePairBase *)(uintptr_t)((cls_105b81b0 *)param_1));
    ((cls_105b81b0 *)param_1)->field_0x0 = 0x105d7118/*ROM*/;
    ((cls_105b81b0 *)param_1)->field1_0x4 = param_2 + -1;
    ((cls_105b81b0 *)param_1)->field2_0x8 = 0;
    ((cls_105b81b0 *)param_1)->field3_0xc = 0;
  }
  return (cls_105b81b0 *)param_1;
}

/* @k10d cls_105d7118_delete @ 0x10520456
 * name: verified (structural evidence: stores vtable 0x105d7118 to *this; heap_free(this) under (param_2 & 1))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7118 (vtable 0x105d7118): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7118 to *this; heap_free(this) under (param_2 & 1)
 * @end */

__attribute__((noinline)) void cls_105d7118_delete(cls_105d7118 *param_1,uint param_2)

{
  if (param_1 != (cls_105d7118 *)0x0) {
    param_1->field_0x0 = 0x105d7118/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    usb_pipe_pair_base_delete((UsbPipePairBase *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_1_stub_10520496 @ 0x10520496
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after cls_105d7118_delete 0x10520456)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10520496(void)

{
  return 1;
}

/* @k10d query_object_slot_three_1052049a @ 0x1052049a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Reads a virtual slot 3 value from an object pointer stored at offset 8, or returns 1 if
 *   null.
 * summary:
 *   The function first clears the 4-byte field at offset 0xc of the input structure. It
 *   then dereferences the pointer at offset 8. If that pointer is null, it returns 1.
 *   Otherwise, it performs a virtual call to slot 3 (offset 0x1c in the vtable) on the
 *   object, passing the object pointer adjusted by the short value at vtable offset 0x18.
 *   The result of this call is returned.
 * @end */

__attribute__((noinline)) uint32_t query_object_slot_three_1052049a(cls_105d7118 *param_1)

{
  int *piVar1;
  uint32_t uVar2;
  
  param_1->field_0xc = 0;
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 == (int *)0x0) {
    uVar2 = 1;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1);
  }
  return uVar2;
}

/* @k10d empty_stub_105204c6 @ 0x105204c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after query_object_slot_three_1052049a 0x1052049a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_105204c6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_105204c8 @ 0x105204c8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after query_object_slot_three_1052049a 0x1052049a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_105204c8(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d invoke_virtual_slot_and_branch_on_two @ 0x105204ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_and_branch_on_two(cls_105d7118 *param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  param_1->field_0xc = param_3;
  iVar1 = *(int *)param_1->field_0x8;
  iVar1 = (((vtbl_entry*)(iVar1))[8].fn)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[8].adj,param_2,param_3);
  if (iVar1 == 2) {
    dispatch_event_if_enabled((uint32_t)(param_1),2);
  }
  return;
}

/* @k10d invoke_virtual_slot_and_conditional_callback_105204fe @ 0x105204fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_and_conditional_callback_105204fe(cls_105d7118 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x8;
  iVar1 = (((vtbl_entry*)(iVar1))[9].fn)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[9].adj);
  if ((iVar1 == 2) && (param_1->field_0xc != 0)) {
    dispatch_event_if_enabled((uint32_t)(param_1),2);
  }
  return;
}

/* @k10d invoke_virtual_slot_and_branch @ 0x10520532
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_and_branch(cls_105d7118 *param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  param_1->field_0xc = param_3;
  iVar1 = *(int *)param_1->field_0x8;
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[6].adj,param_2,param_3);
  if (iVar1 == 2) {
    invoke_event_handler_if_masked((uint32_t)(param_1),2);
  }
  return;
}

/* @k10d invoke_virtual_slot_and_conditional_callback_10520562 @ 0x10520562
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_and_conditional_callback_10520562(cls_105d7118 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x8;
  iVar1 = (((vtbl_entry*)(iVar1))[7].fn)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[7].adj);
  if ((iVar1 == 2) && (param_1->field_0xc != 0)) {
    invoke_event_handler_if_masked((uint32_t)(param_1),2);
  }
  return;
}

/* @k10d dispatch_event_if_enabled @ 0x10520596
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Checks an event object's flags and dispatches a virtual handler if the event is enabled
 *   and not already handled.
 * summary:
 *   The function reads a pointer at offset 0xc of the object in param_1. If valid, it
 *   clears the pointer and checks a flag byte at offset 0x10 and a bitmask at offset 8. If
 *   the event is enabled (flag is 0) and the bitmask at offset 4 of param_1 does not
 *   overlap with the event's mask, it invokes a virtual method (slot 8) on the object
 *   pointed to by param_1+8. The return value is either the original param_2 or the result
 *   of the virtual call.
 * @end */

__attribute__((noinline)) uint32_t dispatch_event_if_enabled(int param_1,uint32_t param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  if ((*(int *)(param_1 + 8) != 0) && (iVar2 = *(int *)(param_1 + 0xc), iVar2 != 0)) {
    uVar3 = *(uint *)(iVar2 + 8);
    cVar1 = *(char *)(iVar2 + 0x10);
    *(uint32_t *)(param_1 + 0xc) = 0;
    if ((cVar1 == '\0') && ((uVar3 != 0 && ((*(uint *)(param_1 + 4) & uVar3) == 0)))) {
      iVar2 = **(int **)(param_1 + 8);
      param_2 = (((vtbl_entry*)(iVar2))[8].fn)
                          ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[8].adj,1,0);
    }
  }
  return param_2;
}

/* @k10d invoke_event_handler_if_masked @ 0x105205e8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Checks a condition bitmask and invokes a virtual method on an object if the condition
 *   is met.
 * summary:
 *   The function reads a pointer at offset 0xc of the first argument. If valid, it checks a
 *   flag byte and a bitmask at offset 4. If the mask does not contain the condition bits,
 *   it performs a virtual call (slot 6) on the object pointed to by the first argument's
 *   offset 8. The result of the call or the second parameter is returned.
 * @end */

__attribute__((noinline)) uint32_t invoke_event_handler_if_masked(int param_1,uint32_t param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  
  if ((*(int *)(param_1 + 8) != 0) && (iVar2 = *(int *)(param_1 + 0xc), iVar2 != 0)) {
    uVar3 = *(uint *)(iVar2 + 0xc);
    cVar1 = *(char *)(iVar2 + 0x10);
    *(uint32_t *)(param_1 + 0xc) = 0;
    if ((cVar1 == '\0') && ((uVar3 != 0 && ((*(uint *)(param_1 + 4) & uVar3) == 0)))) {
      iVar2 = **(int **)(param_1 + 8);
      param_2 = (((vtbl_entry*)(iVar2))[6].fn)
                          ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar2))[6].adj,1,0);
    }
  }
  return param_2;
}

/* @k10d allocate_pixel_buffer_struct @ 0x1052063a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a 0x14-byte structure containing a pixel count, a stride, and
 *   a pointer to a zeroed array of pixel slots.
 * summary:
 *   The function allocates a 0x14-byte control block and initializes its fields based on
 *   the input parameters. It allocates a secondary buffer for pixel data (param_5) and a
 *   tertiary buffer for an array of pointers (param_1[0]), zeroing the latter. It calls
 *   cls_105d6d30_new to initialize the first element of the pointer array, passing the
 *   pixel data buffer and count. The total size of the pointer array is calculated as
 *   (param_2 * param_4) + (param_3 & 1).
 * @end */

uint32_t *
allocate_pixel_buffer_struct(uint32_t *param_1,short param_2,ushort param_3,int param_4,uint16_t *param_5)

{
  uint uVar1;
  ushort uVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  int *piVar6;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    *(char *)(param_1 + 1) = (char)(param_3 & 1);
    *(char *)((int)param_1 + 5) = (char)param_2;
    *(ushort *)((int)param_1 + 6) = (param_3 & 1) + param_2;
    *(char *)(param_1 + 2) = (char)param_4;
    param_1[3] = 0;
    *(uint8_t *)(param_1 + 4) = 0;
    if (param_4 != 0) {
      uVar3 = heap_alloc_2((uint)*(byte *)(param_1 + 2) << 1);
      param_1[3] = uVar3;
      uVar1 = 0;
      if (*(char *)(param_1 + 2) != '\0') {
        do {
          *(uint16_t *)(param_1[3] + uVar1 * 2) = *param_5;
          uVar1 = uVar1 + 1 & 0xff;
          param_5 = param_5 + 1;
        } while (uVar1 < *(byte *)(param_1 + 2));
      }
      *(ushort *)((int)param_1 + 6) =
           param_2 * (ushort)*(byte *)(param_1 + 2) + (ushort)*(byte *)(param_1 + 1);
    }
    puVar4 = (uint32_t *)heap_alloc_2((uint)*(ushort *)((int)param_1 + 6) << 2);
    *param_1 = (uintptr_t)(puVar4);
    uVar2 = 0;
    if (*(short *)((int)param_1 + 6) != 0) {
      do {
        *puVar4 = 0;
        uVar2 = uVar2 + 1;
        puVar4 = puVar4 + 1;
      } while (uVar2 < *(ushort *)((int)param_1 + 6));
    }
    if (*(byte *)(param_1 + 2) != 0) {
      piVar6 = (int *)*param_1;
      iVar5 = cls_105d6d30_new((cls_105d6d30 *)0x0,(uint16_t *)param_1[3],
                               (uint)*(byte *)(param_1 + 2));
      *piVar6 = iVar5;
    }
  }
  return param_1;
}

/* @k10d destroy_object_members_10520720 @ 0x10520720
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 278_sr_calibration_ui (unit names are model-proposed)
 * purpose:
 *   Destroys member objects in a container and optionally frees the object itself.
 * summary:
 *   Iterates over a count of member pointers stored in a heap-allocated array (param_1[0]),
 *   calling a virtual destructor (slot 1) on each non-null member and clearing the pointer.
 *   Calls heap_free_2 on param_1[3] and param_1[0] before zeroing them. If param_2 bit 0 is
 *   set, calls heap_free on param_1. The caller cls_105d7078_delete is a verified deleting
 *   destructor, indicating this function performs the member cleanup phase of object
 *   destruction.
 * @end */

__attribute__((noinline)) void destroy_object_members_10520720(int *param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  if (param_1 != (int *)0x0) {
    heap_free_2((cls_105c0074 *)param_1[3]);
    param_1[3] = 0;
    for (uVar2 = (uint)*(ushort *)((int)param_1 + 6); uVar2 != 0; uVar2 = uVar2 - 1 & 0xffff) {
      iVar3 = (uVar2 - 1) * 4;
      iVar1 = *(int *)(*param_1 + iVar3);
      if (iVar1 != 0) {
        (((vtbl_entry*)(*(int *)(iVar1 + 8)))[1].fn)(*(short *)(*(int *)(iVar1 + 8) + 8) + iVar1,3);
      }
      *(uint32_t *)(*param_1 + iVar3) = 0;
    }
    heap_free_2((cls_105c0074 *)*param_1);
    *param_1 = 0;
    heap_free_2((cls_105c0074 *)param_1[3]);
    param_1[3] = 0;
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_105207b2 @ 0x105207b2
 * unit: 278_sr_calibration_ui (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

uint32_t FUN_105207b2(int *param_1,uint32_t param_2,int param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if (param_3 < (int)(uint)*(byte *)((int)param_1 + 5)) {
    uVar1 = (uint)*(byte *)(param_1 + 1) + param_3 & 0xff;
    if (((param_4 != 0) && (*(char *)(param_1 + 2) != '\0')) &&
       (uVar2 = 0, *(char *)(param_1 + 2) != '\0')) {
      do {
        if (*(ushort *)(param_1[3] + uVar2 * 2) == param_4) {
          uVar1 = uVar2 * *(byte *)((int)param_1 + 5) + uVar1 & 0xff;
          break;
        }
        uVar2 = uVar2 + 1 & 0xff;
      } while (uVar2 < *(byte *)(param_1 + 2));
    }
    *(uint32_t *)(uVar1 * 4 + *param_1) = param_2;
    uVar3 = 1;
    *(char *)(param_1 + 4) = *(char *)(param_1 + 4) + *(char *)(*(int *)(uVar1 * 4 + *param_1) + 4);
  }
  return uVar3;
}

/* @k10d FUN_1052081e @ 0x1052081e
 * unit: 278_sr_calibration_ui (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

__attribute__((noinline)) uint32_t FUN_1052081e(int *param_1,uint param_2,uint param_3)

{
  uint32_t uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if ((int)param_2 < (int)((uint)*(byte *)((int)param_1 + 5) + (uint)*(byte *)(param_1 + 1))) {
    if ((((*(byte *)(param_1 + 1) == 0) || (param_2 != 0)) && (param_3 != 0)) &&
       ((*(char *)(param_1 + 2) != '\0' && (uVar2 = 0, *(char *)(param_1 + 2) != '\0')))) {
      do {
        if (*(ushort *)(param_1[3] + uVar2 * 2) == param_3) {
          param_2 = uVar2 * *(byte *)((int)param_1 + 5) + param_2 & 0xff;
          break;
        }
        uVar2 = uVar2 + 1 & 0xff;
      } while (uVar2 < *(byte *)(param_1 + 2));
    }
    uVar1 = *(uint32_t *)(*param_1 + param_2 * 4);
  }
  return uVar1;
}

