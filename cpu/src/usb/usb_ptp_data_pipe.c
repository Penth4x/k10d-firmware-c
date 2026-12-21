#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "usb_ptp_data_pipe.h"

/* @k10d cls_105b7f50_new @ 0x104b2e90
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b7f50; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7f50 (vtable 0x105b7f50, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b7f50; returns param_1
 * @end */
UsbPtpDataPipe *usb_ptp_data_pipe_new(UsbPtpDataPipe *self)
{
  int iVar2;
  uint32_t uVar1;

  if ((self != (UsbPtpDataPipe *)0x0) ||
     (self = (UsbPtpDataPipe *)heap_alloc((void *)sizeof(UsbPtpDataPipe)), self != (UsbPtpDataPipe *)0x0)) {
    usb_ep_pipe_base_new(&self->base);
    self->base.vtable = 0x105b7f50/*ROM*/;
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

/* @k10d cls_105b7f50_delete @ 0x104b2f04
 * name: verified (structural evidence: stores vtable 0x105b7f50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7f50 (vtable 0x105b7f50): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7f50 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_ptp_data_pipe_delete(UsbPtpDataPipe *self, uint param_2)
{
  if (self != (UsbPtpDataPipe *)0x0) {
    self->base.vtable = 0x105b7f50/*ROM*/;
    usb_xfer_buf_delete(self->xfer_buf, 3);
    usb_ep_pipe_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d query_child_object_flag @ 0x104b2f48
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets a field and calls a virtual method on a child object to check a boolean status.
 * summary:
 *   The function first calls an external function at 0x104ad2ea with the value at offset
 *   0xc of the input object. It then clears the field at offset 0x18. It retrieves a
 *   pointer from offset 8 and, if non-null, invokes virtual slot 3 (offset 0x1c) on that
 *   object. The return value is 1 if the virtual call returns a non-zero value with bit 0
 *   set, or if the pointer is null; otherwise it is 0.
 * @end */
uint32_t usb_ptp_data_pipe_reset(UsbPtpDataPipe *self)
{
  int *piVar1;
  uint uVar2;
  uint32_t uVar3;

  usb_xfer_buf_init_full(self->xfer_buf, 0, 0, 0);
  self->xfer_state = 0;
  piVar1 = (int *)self->ep;
  uVar3 = 1;
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry *)(*piVar1))[3].fn)((int)((vtbl_entry *)(*piVar1))[3].adj + (int)(uintptr_t)piVar1, 0);
    uVar3 = 1;
    if ((uVar2 & 1) == 0) {
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* @k10d FUN_104b2f96 @ 0x104b2f96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after query_child_object_flag 0x104b2f48)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_ptp_data_pipe_set_ep(UsbPtpDataPipe *self, void *ep)
{
  if (ep != (void *)0x0) {
    self->ep = ep;
  }
  return ep != (void *)0x0;
}

/* @k10d FUN_104b2fa6 @ 0x104b2fa6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 214_settings_manager (address-natural: after query_child_object_flag 0x104b2f48)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool usb_ptp_data_pipe_set_cb(UsbPtpDataPipe *self, void *cb)
{
  if (cb != (void *)0x0) {
    self->cb = cb;
  }
  return cb != (void *)0x0;
}

/* @k10d check_and_dispatch_state_change_104b2fb6 @ 0x104b2fb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_ptp_data_pipe_on_rx_done(UsbPtpDataPipe *self)
{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;

  piVar1 = (int *)self->ep;
  uVar2 = 0;
  if ((piVar1 != (int *)0x0) && (self->xfer_state == 3)) {
    iVar3 = (((vtbl_entry *)(*piVar1))[7].fn)((int)((vtbl_entry *)(*piVar1))[7].adj + (int)(uintptr_t)piVar1);
    if ((iVar3 == 2) || (iVar3 == 4)) {
      self->xfer_state = 0;
      iVar4 = *(int *)self->cb;
      (((vtbl_entry *)iVar4)[11].fn)
                ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar4)[11].adj, iVar3 == 4,
                 self->xfer_buf->write_pos);
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d check_and_dispatch_state_transition @ 0x104b301a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_ptp_data_pipe_on_tx_done(UsbPtpDataPipe *self)
{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;

  piVar1 = (int *)self->ep;
  uVar2 = 0;
  if ((piVar1 != (int *)0x0) && (self->xfer_state == 4)) {
    iVar3 = (((vtbl_entry *)(*piVar1))[9].fn)((int)((vtbl_entry *)(*piVar1))[9].adj + (int)(uintptr_t)piVar1);
    if ((iVar3 == 2) || (iVar3 == 4)) {
      self->xfer_state = 0;
      iVar4 = *(int *)self->cb;
      (((vtbl_entry *)iVar4)[10].fn)
                ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar4)[10].adj, iVar3 == 4,
                 self->xfer_buf->read_pos);
    }
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d call_once_if_flag_zero @ 0x104b3080
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ptp_data_pipe_prep_rx(UsbPtpDataPipe *self, uint32_t buf, uint32_t len)
{
  bool bVar1;

  bVar1 = self->xfer_state == 0;
  if (bVar1) {
    usb_xfer_buf_init_empty(self->xfer_buf, buf, len, 0);
    self->xfer_state = 1;
  }
  return bVar1;
}

/* @k10d init_object_if_flag_zero @ 0x104b30ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ptp_data_pipe_prep_tx(UsbPtpDataPipe *self, uint32_t buf, uint32_t len)
{
  bool bVar1;

  bVar1 = self->xfer_state == 0;
  if (bVar1) {
    usb_xfer_buf_init_full(self->xfer_buf, buf, len, 0);
    self->xfer_state = 2;
  }
  return bVar1;
}

/* @k10d process_pending_state_transition_104b30dc @ 0x104b30dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state field at offset 0x18, transitions it to 3, invokes a virtual method, and
 *   conditionally resets state based on the result.
 * summary:
 *   The function reads an integer at param_1 + 0x18. If it equals 1, it sets it to 3 and
 *   calls a virtual method (slot 5) on the object at param_1 + 8. If the return value is 2
 *   or 4, it resets the state to 0 and calls a virtual method (slot 11) on the object at
 *   param_1 + 4. Returns 1 if the initial condition was met, 0 otherwise. No specific
 *   camera subsystem is identifiable from the generic object manipulation.
 * @end */
uint32_t usb_ptp_data_pipe_start_rx(UsbPtpDataPipe *self)
{
  uint32_t uVar1;
  int iVar2;
  int iVar3;

  uVar1 = 0;
  if (self->xfer_state == 1) {
    self->xfer_state = 3;
    iVar2 = *(int *)self->ep;
    iVar2 = (((vtbl_entry *)iVar2)[6].fn)
                      ((int)(uintptr_t)self->ep + (int)((vtbl_entry *)iVar2)[6].adj, 1,
                       (uint32_t)(uintptr_t)self->xfer_buf);
    if ((iVar2 == 2) || (iVar2 == 4)) {
      self->xfer_state = 0;
      iVar3 = *(int *)self->cb;
      (((vtbl_entry *)iVar3)[11].fn)
                ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar3)[11].adj, iVar2 == 4,
                 self->xfer_buf->write_pos);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d process_state_transition_104b3148 @ 0x104b3148
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Transitions an object from state 2 to 4, invokes a virtual method, and conditionally
 *   triggers a follow-up action.
 * summary:
 *   The function checks if the field at offset 0x18 is 2. If so, it sets it to 4 and calls
 *   virtual slot 8 on the object at offset 8. If the result is 2 or 4, it resets the state
 *   to 0 and calls virtual slot 10 on the object at offset 4, passing a boolean flag
 *   indicating if the result was 4. Returns 1 if the transition occurred, 0 otherwise.
 * @end */
uint32_t usb_ptp_data_pipe_start_tx(UsbPtpDataPipe *self)
{
  uint32_t uVar1;
  int iVar2;
  int iVar3;

  uVar1 = 0;
  if (self->xfer_state == 2) {
    self->xfer_state = 4;
    iVar2 = *(int *)self->ep;
    iVar2 = (((vtbl_entry *)iVar2)[8].fn)
                      ((int)(uintptr_t)self->ep + (int)((vtbl_entry *)iVar2)[8].adj, 1,
                       (uint32_t)(uintptr_t)self->xfer_buf);
    if ((iVar2 == 2) || (iVar2 == 4)) {
      self->xfer_state = 0;
      iVar3 = *(int *)self->cb;
      (((vtbl_entry *)iVar3)[10].fn)
                ((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar3)[10].adj, iVar2 == 4,
                 self->xfer_buf->read_pos);
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d store_result_at_offset_0x14_104b31b6 @ 0x104b31b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a field from param_1 and stores the return value at param_1+0x14.
 * summary:
 *   Reads the 4-byte value at param_1+0x10 and passes it, along with param_2, param_3, and
 *   the constant 0x200, to copy_bytes_with_alignment. The return value from that call is
 *   written to param_1+0x14. The function then returns 1. The specific role of
 *   copy_bytes_with_alignment is unknown, so the operation is described mechanically.
 * @end */
uint32_t usb_ptp_data_pipe_stage_buf(UsbPtpDataPipe *self, uint32_t *src, uint32_t len)
{
  uint32_t uVar1;

  uVar1 = usb_buf_copy_words32(self->staging_buf, src, len, 0x200);
  self->staging_len = uVar1;
  return 1;
}

/* @k10d invoke_two_virtual_methods_104b31d8 @ 0x104b31d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_ptp_data_pipe_notify_ctrl(UsbPtpDataPipe *self)
{
  int iVar1;

  (((vtbl_entry *)(uintptr_t)self->base.vtable)[2].fn)((int)((vtbl_entry *)(uintptr_t)self->base.vtable)[2].adj + (int)(uintptr_t)self);
  iVar1 = *(int *)self->cb;
  (((vtbl_entry *)iVar1)[12].fn)((int)(uintptr_t)self->cb + (int)((vtbl_entry *)iVar1)[12].adj, self->staging_buf, self->staging_len);
  return;
}
