#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"
#include "scsi_cdb_base.h"

/* @k10d cls_105b7810_new @ 0x104aef62
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b7810; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7810 (vtable 0x105b7810, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b7810; returns param_1
 * @end */
ScsiCdbBase *scsi_cdb_base_new(ScsiCdbBase *self)
{
  byte bVar1;
  uint32_t *puVar2;

  if ((self != (ScsiCdbBase *)0x0) ||
     (self = (ScsiCdbBase *)heap_alloc((void *)sizeof(ScsiCdbBase)), self != (ScsiCdbBase *)0x0)) {
    self->vtable = 0x105b7810/*ROM*/;
    self->transport = (void *)0x0;
    puVar2 = (uint32_t *)heap_alloc_2(0x20);
    self->cdb_buf = (uint8_t *)puVar2;
    self->cdb_len = 0;
    self->xfer_len = 0;
    self->xfer_done = 0;
    bVar1 = 0;
    self->status_ok = 0;
    puVar2 = (uint32_t *)self->cdb_buf;
    do {
      *puVar2 = 0;
      bVar1 = bVar1 + 1;
      puVar2 = puVar2 + 1;
    } while (bVar1 < 8);
  }
  return self;
}

/* @k10d cls_105b7810_delete @ 0x104aefc4
 * name: verified (structural evidence: stores vtable 0x105b7810 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7810 (vtable 0x105b7810): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7810 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_cdb_base_delete(ScsiCdbBase *self, uint param_2)
{
  if (self != (ScsiCdbBase *)0x0) {
    self->vtable = 0x105b7810/*ROM*/;
    scsi_cdb_base_reset(self);
    heap_free_2((void *)self->cdb_buf);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d clear_struct_fields_104af000 @ 0x104af000
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_reset(ScsiCdbBase *self)
{
  self->cdb_buf = (uint8_t *)0x0;
  self->cdb_len = 0;
  self->xfer_done = 0;
  self->status_ok = 0;
  return 1;
}

/* @k10d init_object_with_buffer_and_callback_104af018 @ 0x104af018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
int scsi_cdb_base_dispatch(ScsiCdbBase *self, uint8_t *cdb, int cdb_len, uint32_t arg4, uint32_t arg5,
                 uint32_t arg6)
{
  int ret = 0;
  self->cdb_len = 0;
  self->xfer_done = 0;
  self->status_ok = 0;
  if ((cdb != (uint8_t *)0x0) && (cdb_len != 0)) {
    usb_buf_copy_bytes(self->cdb_buf, cdb, (uint)cdb_len, 0U);
    self->cdb_len = (uint32_t)cdb_len;
    ret = (int)(((vtbl_entry *)(uintptr_t)self->vtable)[2].fn)
              (((vtbl_entry *)(uintptr_t)self->vtable)[2].adj + (int)(uintptr_t)self, arg4, arg5, arg6);
  }
  return ret;
}

/* @k10d increment_field_and_invoke_virtual @ 0x104af072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_on_data_done(ScsiCdbBase *self, int bytes)
{
  self->xfer_done = self->xfer_done + bytes;
  return (((vtbl_entry *)(uintptr_t)self->vtable)[3].fn)
            (((vtbl_entry *)(uintptr_t)self->vtable)[3].adj + (int)(uintptr_t)self, bytes);
}

/* @k10d dispatch_virtual_slot_two_104af096 @ 0x104af096
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards a virtual call to slot 2 of an object by delegating to read_big_endian_bytes
 *   with an adjusted this pointer.
 * summary:
 *   The function takes an object pointer (param_1), reads the vtable pointer at offset 4,
 *   adds param_2 to it, and calls read_big_endian_bytes with that adjusted pointer and
 *   param_3. It returns the result of that call directly. All callers are verified virtual
 *   method slot 2 implementations of various classes, indicating this is a common base-
 *   class or shared implementation for that virtual slot. The specific behavior depends
 *   entirely on read_big_endian_bytes, whose role is not provided.
 * @end */
uint32_t scsi_cdb_base_read_be(ScsiCdbBase *self, int offset, uint32_t width)
{
  uint32_t uVar1;

  uVar1 = usb_buf_read_be((int)(uintptr_t)self->cdb_buf + offset, width);
  return uVar1;
}

/* @k10d invoke_virtual_slot_1 @ 0x104af0ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_recv_data(ScsiCdbBase *self, uint32_t buf, int len, uint32_t arg4)
{
  uint32_t uVar1;
  int iVar2;

  self->xfer_len = len;
  iVar2 = *(int *)self->transport;
  uVar1 = (((vtbl_entry *)iVar2)[1].fn)((int)(uintptr_t)self->transport + (int)*(short *)(iVar2 + 8), buf, len, arg4);
  return uVar1;
}

/* @k10d invoke_virtual_slot_two_104af0c8 @ 0x104af0c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_send_data(ScsiCdbBase *self, void *buf, int len)
{
  uint32_t uVar1;
  int iVar2;

  self->xfer_len = len;
  iVar2 = *(int *)self->transport;
  uVar1 = (((vtbl_entry *)iVar2)[2].fn)((int)(uintptr_t)self->transport + (int)((vtbl_entry *)iVar2)[2].adj, buf, len);
  return uVar1;
}

/* @k10d invoke_virtual_slot_3_104af0e6 @ 0x104af0e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a field and invokes virtual slot 3 of the object pointed to by param_1.
 * summary:
 *   The function writes 0 to param_1[3]. It then performs a Cfront-style virtual call: it
 *   loads the vtable pointer from *param_1, reads the function pointer at offset 0x1c (slot
 *   3), and calls it with the this-pointer adjusted by the short at vtable offset 0x18. No
 *   other side effects are visible.
 * @end */
void scsi_cdb_base_send_status_ok(ScsiCdbBase *self)
{
  int iVar1;

  self->xfer_len = 0;
  iVar1 = *(int *)self->transport;
  (((vtbl_entry *)iVar1)[3].fn)((int)(uintptr_t)self->transport + (int)((vtbl_entry *)iVar1)[3].adj);
  return;
}

/* @k10d invoke_virtual_slot_4_104af106 @ 0x104af106
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_send_status_fail(ScsiCdbBase *self)
{
  uint32_t uVar1;
  int iVar2;

  self->xfer_len = 0;
  iVar2 = *(int *)self->transport;
  uVar1 = (((vtbl_entry *)iVar2)[4].fn)((int)(uintptr_t)self->transport + (int)((vtbl_entry *)iVar2)[4].adj);
  return uVar1;
}
