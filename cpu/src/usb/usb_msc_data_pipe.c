#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "usb_msc_data_pipe.h"

/* @k10d cls_105b7f38_new @ 0x104b2a86
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b7f38; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7f38 (vtable 0x105b7f38, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b7f38; returns param_1
 * @end */
UsbMscDataPipe *usb_msc_data_pipe_new(UsbMscDataPipe *self)
{
  int iVar2;
  uint32_t uVar1;

  if ((self != (UsbMscDataPipe *)0x0) ||
     (self = (UsbMscDataPipe *)heap_alloc((void *)sizeof(UsbMscDataPipe)), self != (UsbMscDataPipe *)0x0)) {
    usb_ep_pipe_base_new(&self->base);
    self->base.vtable = 0x105b7f38/*ROM*/;
    self->cb = (void *)0x0;
    self->ep = (void *)0x0;
    self->xfer_buf = usb_xfer_buf_new((UsbXferBuf *)0x0);
    iVar2 = usb_buf_div_pow2(0x200, 4, 1);
    uVar1 = heap_alloc_2(iVar2 << 2);
    self->staging_buf = (void *)(uintptr_t)uVar1;
    self->staging_len = 0;
    self->xfer_state = 0;
  }
  return self;
}

/* @k10d cls_105b7f38_delete @ 0x104b2afa
 * name: verified (structural evidence: stores vtable 0x105b7f38 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7f38 (vtable 0x105b7f38): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7f38 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_msc_data_pipe_delete(UsbMscDataPipe *self, uint param_2)
{
  if (self != (UsbMscDataPipe *)0x0) {
    self->base.vtable = 0x105b7f38/*ROM*/;
    heap_free_2((cls_105c0074 *)self->staging_buf);
    usb_xfer_buf_delete(self->xfer_buf, 3);
    usb_ep_pipe_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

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
uint32_t usb_msc_data_pipe_reset(UsbMscDataPipe *self)
{
  int *piVar1;
  uint uVar2;
  uint32_t uVar3;

  usb_xfer_buf_init_empty(self->xfer_buf, 0, 0, 0);
  self->xfer_state = 0;
  piVar1 = (int *)self->ep;
  if (piVar1 == (int *)0x0) {
    uVar3 = 1;
  }
  else {
    uVar2 = (((vtbl_entry *)(*piVar1))[3].fn)((int)((vtbl_entry *)(*piVar1))[3].adj + (int)(uintptr_t)piVar1, 0);
    uVar3 = 1;
    if ((uVar2 & 1) == 0) {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d FUN_104b2b98 @ 0x104b2b98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after query_child_state_flag 0x104b2b4a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_msc_data_pipe_set_ep(UsbMscDataPipe *self, void *ep)
{
  if (ep != (void *)0x0) {
    self->ep = ep;
  }
  return ep != (void *)0x0;
}

/* @k10d FUN_104b2ba8 @ 0x104b2ba8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after query_child_state_flag 0x104b2b4a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_msc_data_pipe_set_cb(UsbMscDataPipe *self, void *cb)
{
  if (cb != (void *)0x0) {
    self->cb = cb;
  }
  return cb != (void *)0x0;
}

/* @k10d check_and_dispatch_event_104b2bb8 @ 0x104b2bb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_data_pipe_on_rx_done(UsbMscDataPipe *self)
{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;

  piVar1 = (int *)self->ep;
  uVar3 = 0;
  if (((piVar1 != (int *)0x0) && (self->xfer_state == 3)) &&
     (iVar2 = (((vtbl_entry *)(*piVar1))[7].fn)((int)((vtbl_entry *)(*piVar1))[7].adj + (int)(uintptr_t)piVar1),
     iVar2 == 2)) {
    self->xfer_state = 0;
    iVar2 = *(int *)self->cb;
    (((vtbl_entry *)iVar2)[5].fn)
              ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar2)[5].adj,
               self->xfer_buf->write_pos);
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d process_object_state_transition_104b2c12 @ 0x104b2c12
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks an object's state field and invokes a virtual method to handle a specific
 *   condition, returning a success flag.
 * summary:
 *   The function validates that a pointer at offset 8 is non-null and the state at offset
 *   0x18 is 4. It then calls a virtual method (slot 9) on the object pointed to by offset
 *   8. If the method returns 2, it resets the state to 0 and calls another virtual method
 *   (slot 6) on the object at offset 4, passing a value from offset 0xc. Returns 1 on
 *   success, 0 otherwise.
 * @end */
uint32_t usb_msc_data_pipe_on_tx_done(UsbMscDataPipe *self)
{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;

  piVar1 = (int *)self->ep;
  uVar3 = 0;
  if (((piVar1 != (int *)0x0) && (self->xfer_state == 4)) &&
     (iVar2 = (((vtbl_entry *)(*piVar1))[9].fn)((int)((vtbl_entry *)(*piVar1))[9].adj + (int)(uintptr_t)piVar1),
     iVar2 == 2)) {
    self->xfer_state = 0;
    iVar2 = *(int *)self->cb;
    (((vtbl_entry *)iVar2)[6].fn)
              ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar2)[6].adj,
               self->xfer_buf->read_pos);
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d lazy_init_field_at_offset_0x18 @ 0x104b2c6e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field at offset 0x18 is zero; if so, calls a helper with the value at
 *   offset 0xc and sets the field to 1.
 * summary:
 *   The function reads the integer at param_1 + 0x18. If it is zero, it invokes the
 *   function at 0x104ad2d4 passing the value stored at param_1 + 0xc, then sets param_1 +
 *   0x18 to 1. It returns true if the initialization was performed (i.e., the field was
 *   initially zero), false otherwise. This is a standard lazy-initialization or one-time
 *   setup pattern.
 * @end */
bool usb_msc_data_pipe_prep_rx(UsbMscDataPipe *self, uint32_t buf, uint32_t len, uint8_t flags)
{
  bool bVar1;

  bVar1 = self->xfer_state == 0;
  if (bVar1) {
    usb_xfer_buf_init_empty(self->xfer_buf, buf, len, flags);
    self->xfer_state = 1;
  }
  return bVar1;
}

/* @k10d check_and_set_flag_if_zero_104b2c9a @ 0x104b2c9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_msc_data_pipe_prep_tx(UsbMscDataPipe *self, uint32_t buf, uint32_t len, uint8_t flags)
{
  bool bVar1;

  bVar1 = self->xfer_state == 0;
  if (bVar1) {
    usb_xfer_buf_init_full(self->xfer_buf, buf, len, flags);
    self->xfer_state = 2;
  }
  return bVar1;
}

/* @k10d process_pending_state_transition_104b2cc6 @ 0x104b2cc6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state field at offset 0x18 and if it is 1, transitions it to 3, invokes a
 *   virtual method, and conditionally resets to 0 based on the result.
 * summary:
 *   The function reads an integer at param_1 + 0x18. If it equals 1, it sets it to 3 and
 *   calls a virtual function (slot 5) on the object at param_1 + 8. If that call returns 2,
 *   it resets the state to 0 and calls a virtual function (slot 3) on the object at param_1
 *   + 4. Returns 1 if the transition was initiated, 0 otherwise.
 * @end */
uint32_t usb_msc_data_pipe_start_rx(UsbMscDataPipe *self)
{
  uint32_t uVar1;
  int iVar2;

  uVar1 = 0;
  if (self->xfer_state == 1) {
    self->xfer_state = 3;
    iVar2 = *(int *)self->ep;
    iVar2 = (((vtbl_entry *)iVar2)[6].fn)
                      ((int)(uintptr_t)self->ep + (int)((vtbl_entry *)iVar2)[6].adj, 1,
                       (uint32_t)(uintptr_t)self->xfer_buf);
    if (iVar2 == 2) {
      self->xfer_state = 0;
      iVar2 = *(int *)self->cb;
      (((vtbl_entry *)iVar2)[5].fn)
                ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar2)[5].adj,
                 self->xfer_buf->write_pos);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d process_state_transition_104b2d26 @ 0x104b2d26
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state field at offset 0x18, transitions it from 2 to 4, invokes a virtual
 *   method, and conditionally resets state or calls another virtual method.
 * summary:
 *   The function acts as a state machine handler. It verifies if the integer at
 *   param_1+0x18 is 2. If so, it sets it to 4 and calls virtual slot 8 (offset 0x44) on the
 *   object pointer at param_1+8. If that call returns 2, it resets the state to 0 and calls
 *   virtual slot 6 (offset 0x34) on the object pointer at param_1+4. Returns 1 if the
 *   initial condition was met, 0 otherwise.
 * @end */
uint32_t usb_msc_data_pipe_start_tx(UsbMscDataPipe *self)
{
  uint32_t uVar1;
  int iVar2;

  uVar1 = 0;
  if (self->xfer_state == 2) {
    self->xfer_state = 4;
    iVar2 = *(int *)self->ep;
    iVar2 = (((vtbl_entry *)iVar2)[8].fn)
                      ((int)(uintptr_t)self->ep + (int)((vtbl_entry *)iVar2)[8].adj, 1,
                       (uint32_t)(uintptr_t)self->xfer_buf);
    if (iVar2 == 2) {
      self->xfer_state = 0;
      iVar2 = *(int *)self->cb;
      (((vtbl_entry *)iVar2)[6].fn)
                ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar2)[6].adj,
                 self->xfer_buf->read_pos);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d invoke_virtual_slot_6_and_7 @ 0x104b2d88
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 6 on an object, and if it returns 4, calls virtual slot 7 on a
 *   second object.
 * summary:
 *   The function checks if the field at offset 0x18 is zero. If so, it sets it to 5,
 *   retrieves an object pointer from offset 8, and calls its virtual slot 6 (offset 0x34).
 *   If the return value is 4, it resets the field to 0 and calls virtual slot 7 (offset
 *   0x3c) on an object pointer from offset 4. Returns 1 if the operation was performed, 0
 *   otherwise.
 * @end */
uint32_t usb_msc_data_pipe_stall_rx(UsbMscDataPipe *self)
{
  uint32_t uVar1;
  int iVar2;

  uVar1 = 0;
  if (self->xfer_state == 0) {
    self->xfer_state = 5;
    iVar2 = *(int *)self->ep;
    iVar2 = (((vtbl_entry *)iVar2)[6].fn)
                      ((int)(uintptr_t)self->ep + (int)((vtbl_entry *)iVar2)[6].adj, 0, 0);
    if (iVar2 == 4) {
      self->xfer_state = 0;
      iVar2 = *(int *)self->cb;
      (((vtbl_entry *)iVar2)[7].fn)((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar2)[7].adj);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d invoke_virtual_slot_8_on_two_objects @ 0x104b2dde
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 8 on two objects stored in a struct if a flag at offset 0x18 is
 *   zero.
 * summary:
 *   Checks if the 4-byte value at param_1+0x18 is zero. If so, sets it to 6, then calls
 *   virtual slot 8 (offset 0x44) on the object at param_1+8 with arguments 0,0. If that
 *   call returns 4, it resets the flag to 0 and calls virtual slot 8 on the object at
 *   param_1+4. Returns 1 if the flag was initially zero, else 0.
 * @end */
uint32_t usb_msc_data_pipe_stall_tx(UsbMscDataPipe *self)
{
  uint32_t uVar1;
  int iVar2;

  uVar1 = 0;
  if (self->xfer_state == 0) {
    self->xfer_state = 6;
    iVar2 = *(int *)self->ep;
    iVar2 = (((vtbl_entry *)iVar2)[8].fn)
                      ((int)(uintptr_t)self->ep + (int)((vtbl_entry *)iVar2)[8].adj, 0, 0);
    if (iVar2 == 4) {
      self->xfer_state = 0;
      iVar2 = *(int *)self->cb;
      (((vtbl_entry *)iVar2)[8].fn)((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar2)[8].adj);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d store_result_at_offset_0x14_104b2e32 @ 0x104b2e32
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a field at offset 0x10 and stores the return value at offset 0x14.
 * summary:
 *   Reads the 4-byte value at param_1+0x10 and passes it, along with param_2, param_3, and
 *   the constant 0x200, to copy_bytes_with_alignment. The return value from that call is
 *   written to param_1+0x14. The function always returns 1. The specific role of
 *   copy_bytes_with_alignment is unknown, so the operation is described mechanically.
 * @end */
uint32_t usb_msc_data_pipe_stage_buf(UsbMscDataPipe *self, uint32_t *src, uint32_t len)
{
  uint32_t uVar1;

  uVar1 = usb_buf_copy_words32(self->staging_buf, src, len, 0x200);
  self->staging_len = uVar1;
  return 1;
}

/* @k10d invoke_two_virtual_methods_104b2e54 @ 0x104b2e54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_data_pipe_notify_ctrl(UsbMscDataPipe *self)
{
  int iVar1;

  (((vtbl_entry *)(uintptr_t)self->base.vtable)[2].fn)((int)((vtbl_entry *)(uintptr_t)self->base.vtable)[2].adj + (int)(uintptr_t)self);
  iVar1 = *(int *)self->cb;
  (((vtbl_entry *)iVar1)[9].fn)((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar1)[9].adj, self->staging_buf, self->staging_len);
  return;
}
