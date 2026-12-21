#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
UsbEp0Pipe *usb_ep0_pipe_new(UsbEp0Pipe *self, uint32_t buf_size)
{
  int iVar1;
  uint32_t uVar2;

  if ((self != (UsbEp0Pipe *)0x0) ||
     (self = (UsbEp0Pipe *)heap_alloc((void *)sizeof(UsbEp0Pipe)), self != (UsbEp0Pipe *)0x0)) {
    usb_ep_pipe_base_new(&self->base);
    self->base.vtable = 0x105b7f20/*ROM*/;
    self->cb = (void *)0x0;
    self->ep = (void *)0x0;
    iVar1 = usb_buf_div_pow2(buf_size, 4, 1);
    uVar2 = heap_alloc_2(iVar1 << 2);
    self->raw_buf = (void *)(uintptr_t)uVar2;
    self->xfer_buf = usb_xfer_buf_new((UsbXferBuf *)0x0);
    usb_xfer_buf_init_empty(self->xfer_buf, (uint32_t)(uintptr_t)self->raw_buf, buf_size, 0);
    usb_xfer_buf_reset(self->xfer_buf, 1);
  }
  return self;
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
void usb_ep0_pipe_delete(UsbEp0Pipe *self, uint param_2)
{
  if (self != (UsbEp0Pipe *)0x0) {
    self->base.vtable = 0x105b7f20/*ROM*/;
    usb_xfer_buf_delete(self->xfer_buf, 3);
    heap_free_2((cls_105c0074 *)self->raw_buf);
    usb_ep_pipe_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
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
uint32_t usb_ep0_pipe_reset(UsbEp0Pipe *self)

{
  int *piVar1;
  uint uVar2;
  uint32_t uVar3;
  
  usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((void*)(self->xfer_buf)),1);
  piVar1 = (int *)self->ep;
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
bool usb_ep0_pipe_set_ep(UsbEp0Pipe *self, void *ep)
{
  if (ep != (void *)0x0) {
    self->ep = ep;
  }
  return ep != (void *)0x0;
}

/* @k10d FUN_104b29de @ 0x104b29de
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
bool usb_ep0_pipe_set_cb(UsbEp0Pipe *self, void *cb)
{
  if (cb != (void *)0x0) {
    self->cb = cb;
  }
  return cb != (void *)0x0;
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
uint32_t usb_ep0_pipe_send_status(UsbEp0Pipe *self)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (((int)(uintptr_t)self->ep != 0) &&
     (iVar1 = (((vtbl_entry*)((int)self->base.vtable))[2].fn)((int)((vtbl_entry*)((int)self->base.vtable))[2].adj + (int)(uintptr_t)self),
     iVar1 != 0)) {
    iVar1 = *(int *)(int)(uintptr_t)self->ep;
    (((vtbl_entry*)(iVar1))[6].fn)((int)(uintptr_t)self->ep + (int)((vtbl_entry*)(iVar1))[6].adj,1,(uint32_t)(uintptr_t)self->xfer_buf);
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d invoke_virtual_slot_7_104b2a3a @ 0x104b2a3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ep0_pipe_stall(UsbEp0Pipe *self)
{
  int *piVar1;

  piVar1 = (int *)self->ep;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry *)(*piVar1))[7].fn)((int)((vtbl_entry *)(*piVar1))[7].adj + (int)(uintptr_t)piVar1);
  }
  return piVar1 != (int *)0x0;
}

/* @k10d invoke_virtual_slot_9_104b2a60 @ 0x104b2a60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ep0_pipe_clear_stall(UsbEp0Pipe *self)
{
  int *piVar1;

  piVar1 = (int *)self->ep;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry *)(*piVar1))[9].fn)((int)((vtbl_entry *)(*piVar1))[9].adj + (int)(uintptr_t)piVar1);
  }
  return piVar1 != (int *)0x0;
}
