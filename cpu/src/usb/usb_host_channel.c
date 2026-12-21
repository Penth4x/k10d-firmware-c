/* ---------------------------------------------------------------------------
 * usb_host_channel.c — UsbHostChannel (vtable 0x105ab720, 0x2c bytes: USB/PTP tether storage transfer channel), 20 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "object_base.h"
#include "sdfs_driver.h"
#include "settings_snapshot.h"
#include "usb_host_channel.h"

/* @k10d usb_host_channel_new @ 0x10482a78
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105ab720; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab720 (vtable 0x105ab720, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105ab720; returns param_1
 * @end */
UsbHostChannel *usb_host_channel_new(UsbHostChannel *self)

{
  if ((self != (UsbHostChannel *)0x0) ||
     (self = (UsbHostChannel *)heap_alloc((void *)sizeof(UsbHostChannel)), self != (UsbHostChannel *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    sdfs_iface_new((cls_105ab430 *)&self->sdfs_vtable);
    client_handler_base_new((ClientHandlerBase *)(void *)((cls_1059e4b0 *)&self->xfer_vtable));
    self->vtable = 0x105ab720/*ROM*/;
    self->sdfs_vtable = 0x105ab780/*ROM*/;
    self->xfer_vtable = 0x105ab7b8/*ROM*/;
    self->pending_op = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)self->sem));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->evflag));
    self->locked = 0;
    self->arg_a = 0;
    self->arg_b = 0;
  }
  return self;
}

/* @k10d usb_host_channel_delete @ 0x10482b08
 * name: verified (structural evidence: stores vtable 0x105ab720 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab720 (vtable 0x105ab720): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab720 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_host_channel_delete(UsbHostChannel *self, uint flags)

{
  if (self != (UsbHostChannel *)0x0) {
    self->vtable = 0x105ab720/*ROM*/;
    self->sdfs_vtable = 0x105ab780/*ROM*/;
    self->xfer_vtable = 0x105ab7b8/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(self->evflag), 2);
    rtos_mutex_delete((RtosMutex *)(void *)self->sem, 2);
    client_handler_base_delete((ClientHandlerBase *)(void *)((cls_1059e4b0 *)&self->xfer_vtable), 0);
    sdfs_iface_delete(&self->sdfs_vtable,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d usb_host_channel_init @ 0x10482b8a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Initializes a field at offset 0x18 and returns whether the field at offset 0x20 is
 *   positive.
 * summary:
 *   Calls forward_three_args_to_helper_10459d64 to write/initialize the 4-byte field at
 *   param_1+0x18 with arguments 1 and 0x1f. Then calls wait_flg_obj to read the value at
 *   param_1+0x20 and returns true if that value is greater than zero. The function acts as
 *   a simple state check on an object of class cls_105ab720.
 * @end */
bool usb_host_channel_init(UsbHostChannel *self)

{
  int iVar1;
  
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)self->sem), 1, 0x1f);
  iVar1 = rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)self->evflag), 0);
  return 0 < iVar1;
}

/* @k10d usb_host_channel_start @ 0x10482bbe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t usb_host_channel_start(void)

{
  return 1;
}

/* @k10d usb_host_channel_stop @ 0x10482bc2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 176_key_screen_registry (address-natural: after usb_host_channel_start 0x10482bbe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
UsbHostChannel *usb_host_channel_stop(UsbHostChannel *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
}

/* @k10d usb_host_channel_open_file @ 0x10482bc4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_open_file(UsbHostChannel *self, uint32_t param_2, uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  (void)param_2;

  rtos_mutex_lock((RtosMutex *)(void *)self->sem);
  iVar1 = (((vtbl_entry*)(self->vtable))[10].fn)((int)((vtbl_entry*)(self->vtable))[10].adj + (int)self);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(self,param_3,0);
    bVar2 = usb_host_channel_wait_ack(self,1);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->sem);
  return bVar2;
}

/* @k10d usb_host_channel_close_file @ 0x10482c14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_close_file(UsbHostChannel *self)

{
  int iVar1;
  bool bVar2;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->sem);
  iVar1 = (((vtbl_entry*)(self->vtable))[10].fn)((int)((vtbl_entry*)(self->vtable))[10].adj + (int)self);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(self,0,0);
    bVar2 = usb_host_channel_wait_ack(self,2);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->sem);
  return bVar2;
}

/* @k10d usb_host_channel_abort @ 0x10482c62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_abort(UsbHostChannel *self)

{
  int iVar1;
  bool bVar2;
  
  rtos_mutex_lock((RtosMutex *)(void *)self->sem);
  iVar1 = (((vtbl_entry*)(self->vtable))[10].fn)((int)((vtbl_entry*)(self->vtable))[10].adj + (int)self);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(self,0,0);
    bVar2 = usb_host_channel_wait_ack(self,0);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->sem);
  return bVar2;
}

/* @k10d usb_host_channel_read @ 0x10482cb0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 10 of an object, then conditionally invokes two helper functions if
 *   the result is non-zero.
 * summary:
 *   The function first calls call_kernel_with_short_id on a sub-object at offset 6. It then
 *   performs a virtual call to slot 10 (offset 0x54) of the object pointed to by param_1.
 *   If the virtual call returns non-zero, it calls usb_host_channel_set_pending with the
 *   object and parameters 3 and 4, and then calls usb_host_channel_wait_ack with the
 *   object and the constant 3, returning the result of the latter. Finally, it calls
 *   check_kernel_call_success_10459d88 on the sub-object at offset 6 and returns false if
 *   the virtual call was zero.
 * @end */
bool usb_host_channel_read(UsbHostChannel *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  (void)param_2;

  rtos_mutex_lock((RtosMutex *)(void *)self->sem);
  iVar1 = (((vtbl_entry*)(self->vtable))[10].fn)((int)((vtbl_entry*)(self->vtable))[10].adj + (int)self);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(self,param_3,param_4);
    bVar2 = usb_host_channel_wait_ack(self,3);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->sem);
  return bVar2;
}

/* @k10d usb_host_channel_write @ 0x10482d06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_write(UsbHostChannel *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  (void)param_2;

  rtos_mutex_lock((RtosMutex *)(void *)self->sem);
  iVar1 = (((vtbl_entry*)(self->vtable))[10].fn)((int)((vtbl_entry*)(self->vtable))[10].adj + (int)self);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(self,param_4,param_3);
    bVar2 = usb_host_channel_wait_ack(self,4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->sem);
  return bVar2;
}

/* @k10d usb_host_channel_is_locked @ 0x10482d5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 176_key_screen_registry (address-natural: after usb_host_channel_write 0x10482d06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t usb_host_channel_is_locked(UsbHostChannel *self)

{
  return self->locked;
}

/* @k10d usb_host_channel_on_transfer @ 0x10482d62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method to check a condition, then dispatches to one of three handlers
 *   based on a byte value at offset 0x859.
 * summary:
 *   The function performs a virtual call on the object in param_1 (slot 10) to retrieve a
 *   status or flag. If the result is non-zero, it reads a byte from param_3 + 0x859 and
 *   branches to one of three callees (usb_host_channel_on_open_ack, usb_host_channel_fill_write_hdr,
 *   usb_host_channel_on_close_ack) depending on whether the byte is 1, 0, or -1. It
 *   returns 0x82 if the virtual call returns 0, 0x81 if the byte is an unexpected value, or
 *   the return value of the selected handler.
 * @end */
uint32_t usb_host_channel_on_transfer(UsbHostChannel *self, uint32_t param_2, int param_3)

{
  char cVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = (((vtbl_entry*)(self->vtable))[10].fn)((int)((vtbl_entry*)(self->vtable))[10].adj + (int)self,param_2,param_3);
  uVar3 = 0x82;
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_3 + 0x859);
    if (cVar1 == '\x01') {
      uVar3 = usb_host_channel_on_open_ack(self,param_3);
    }
    else if (cVar1 == '\0') {
      uVar3 = usb_host_channel_fill_write_hdr(self,param_3);
    }
    else if (cVar1 == 0xff) {
      uVar3 = usb_host_channel_on_close_ack(self);
    }
    else {
      uVar3 = 0x81;
    }
  }
  return uVar3;
}

/* @k10d usb_host_channel_lock @ 0x10482dbc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t usb_host_channel_lock(UsbHostChannel *self)

{
  self->locked = 1;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->evflag), (uint)(3));
  return 1;
}

/* @k10d usb_host_channel_unlock @ 0x10482dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t usb_host_channel_unlock(UsbHostChannel *self)

{
  self->locked = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->evflag), (uint)(3));
  return 1;
}

/* @k10d usb_host_channel_on_open_ack @ 0x10482df8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x14 in param_1 and if non-zero, calls three helper functions
 *   and returns 0, otherwise returns 0x80.
 * summary:
 *   The function reads an integer at offset 0x14 of the object pointed to by param_1. If
 *   this value is zero, it immediately returns 0x80. If the value is non-zero, it calls
 *   settings_snap_get_word with param_2 and 0, calls set_flg_obj on the
 *   pointer at offset 0x20 of param_1, and calls usb_host_channel_clear_pending with param_1,
 *   then returns 0. The specific roles of the callees and the object structure are not
 *   known from the provided context.
 * @end */
uint32_t usb_host_channel_on_open_ack(UsbHostChannel *self, int param_2)

{
  uint32_t uVar1;
  
  if (self->pending_op == 0) {
    uVar1 = 0x80;
  }
  else {
    rtos_event_flag_set((RtosEventFlag *)(void *)(self->evflag), settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_2), 0) == 0 ? 0x1 : 0x2);
    usb_host_channel_clear_pending(self);
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d usb_host_channel_fill_write_hdr @ 0x10482e40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t usb_host_channel_fill_write_hdr(UsbHostChannel *self, int param_2)

{
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), self->pending_op, 1);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), self->arg_a, 2);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), self->arg_b, 3);
  return 0;
}

/* @k10d usb_host_channel_on_close_ack @ 0x10482e80
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x20, calls an init helper, and zeroes a byte at offset 0x28 of
 *   the object.
 * summary:
 *   Takes a pointer to an object, calls set_flg_obj on the field at offset 0x20, invokes
 *   usb_host_channel_clear_pending with the object pointer, then writes 0 to the byte at offset
 *   0x28. Returns 0. The specific subsystem is not determinable from the pseudocode alone.
 * @end */
uint32_t usb_host_channel_on_close_ack(UsbHostChannel *self)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evflag), 0x2);
  usb_host_channel_clear_pending(self);
  self->locked = 0;
  return 0;
}

/* @k10d usb_host_channel_set_pending @ 0x10482ea6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Writes two 32-bit values into a structure at offsets 0xc and 0x10.
 * summary:
 *   The function takes a pointer in param_1 and stores param_2 at offset 0xc and param_3 at
 *   offset 0x10. It performs no other operations and has no callees. The specific role of
 *   the structure fields is not determinable from the pseudocode alone.
 * @end */
void usb_host_channel_set_pending(UsbHostChannel *self, uint32_t a, uint32_t b)

{
  self->arg_a = a;
  self->arg_b = b;
  return;
}

/* @k10d usb_host_channel_clear_pending @ 0x10482eb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void usb_host_channel_clear_pending(UsbHostChannel *self)

{
  self->pending_op = 0;
  self->arg_a = 0;
  self->arg_b = 0;
  return;
}

/* @k10d usb_host_channel_wait_ack @ 0x10482ec4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores a value at offset 0x14 of a struct, calls two helpers on offset 0x20, and
 *   returns whether bit 1 of the result is clear.
 * summary:
 *   The function writes param_2 to *(param_1 + 0x14). It then initializes a local variable
 *   to 0 and calls eventflag_wai_flg with a pointer to *(param_1 + 0x20), the constant 3,
 *   the local variable, and a global data pointer. It subsequently calls eventflag_clr_flg
 *   with the same struct pointer and the local variable. Finally, it returns true if bit 1
 *   of the local variable is not set. The specific roles of the callees and the struct are
 *   not determinable from the provided information.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool usb_host_channel_wait_ack(UsbHostChannel *self, uint32_t op)

{
  uint uStack_c;
  
  self->pending_op = op;
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->evflag), 3, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(self->evflag), uStack_c);
  return (uStack_c & 2) == 0;
}
