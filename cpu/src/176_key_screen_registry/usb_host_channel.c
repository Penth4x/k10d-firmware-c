/* ---------------------------------------------------------------------------
 * usb_host_channel.c — UsbHostChannel (vtable 0x105ab720, 0x2c bytes: USB/PTP tether storage transfer channel), 20 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
uint32_t * usb_host_channel_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x2c), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    sdfs_iface_new((cls_105ab430 *)(param_1 + 1));
    cls_1059e4b0_new((cls_1059e4b0 *)((param_1 + 2)));
    *param_1 = 0x105ab720/*ROM*/;
    param_1[1] = 0x105ab780/*ROM*/;
    param_1[2] = 0x105ab7b8/*ROM*/;
    param_1[5] = 0;
    cls_105a2be0_new((cls_105a2be0 *)((param_1 + 6)));
    cls_105a2af8_new((cls_105a2af8 *)((param_1 + 8)));
    *(uint8_t *)(param_1 + 10) = 0;
    param_1[3] = 0;
    param_1[4] = 0;
  }
  return param_1;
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
void usb_host_channel_delete(cls_105ab720 *param_1, uint param_2)

{
  if (param_1 != (cls_105ab720 *)0x0) {
    param_1->field_0x0 = 0x105ab720/*ROM*/;
    param_1->field_0x4 = 0x105ab780/*ROM*/;
    param_1->field_0x8 = 0x105ab7b8/*ROM*/;
    cls_105a2af8_delete(((char *)param_1 + 0x20),2);
    cls_105a2be0_delete(((char *)param_1 + 0x18),2);
    reset_vtable_and_free_if_flagged_10428202(&param_1->base_1059e4b0,0);
    sdfs_iface_delete(&param_1->field_0x4,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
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
bool usb_host_channel_init(int param_1)

{
  int iVar1;
  
  forward_three_args_to_helper_10459d64((char *)(param_1 + 0x18),1,0x1f);
  iVar1 = wait_flg_obj((char *)(param_1 + 0x20),0);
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
uint32_t usb_host_channel_stop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d usb_host_channel_open_file @ 0x10482bc4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_open_file(int *param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  
  call_kernel_with_short_id(param_1 + 6);
  iVar1 = (((vtbl_entry*)(*param_1))[10].fn)((int)((vtbl_entry*)(*param_1))[10].adj + (int)param_1);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(param_1,param_3,0);
    bVar2 = usb_host_channel_wait_ack(param_1,1);
  }
  check_kernel_call_success_10459d88(param_1 + 6);
  return bVar2;
}

/* @k10d usb_host_channel_close_file @ 0x10482c14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_close_file(int *param_1)

{
  int iVar1;
  bool bVar2;
  
  call_kernel_with_short_id(param_1 + 6);
  iVar1 = (((vtbl_entry*)(*param_1))[10].fn)((int)((vtbl_entry*)(*param_1))[10].adj + (int)param_1);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(param_1,0,0);
    bVar2 = usb_host_channel_wait_ack(param_1,2);
  }
  check_kernel_call_success_10459d88(param_1 + 6);
  return bVar2;
}

/* @k10d usb_host_channel_abort @ 0x10482c62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_abort(int *param_1)

{
  int iVar1;
  bool bVar2;
  
  call_kernel_with_short_id(param_1 + 6);
  iVar1 = (((vtbl_entry*)(*param_1))[10].fn)((int)((vtbl_entry*)(*param_1))[10].adj + (int)param_1);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(param_1,0,0);
    bVar2 = usb_host_channel_wait_ack(param_1,0);
  }
  check_kernel_call_success_10459d88(param_1 + 6);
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
bool usb_host_channel_read(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  
  call_kernel_with_short_id(param_1 + 6);
  iVar1 = (((vtbl_entry*)(*param_1))[10].fn)((int)((vtbl_entry*)(*param_1))[10].adj + (int)param_1);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(param_1,param_3,param_4);
    bVar2 = usb_host_channel_wait_ack(param_1,3);
  }
  check_kernel_call_success_10459d88(param_1 + 6);
  return bVar2;
}

/* @k10d usb_host_channel_write @ 0x10482d06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
bool usb_host_channel_write(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  
  call_kernel_with_short_id(param_1 + 6);
  iVar1 = (((vtbl_entry*)(*param_1))[10].fn)((int)((vtbl_entry*)(*param_1))[10].adj + (int)param_1);
  bVar2 = false;
  if (iVar1 != 0) {
    usb_host_channel_set_pending(param_1,param_4,param_3);
    bVar2 = usb_host_channel_wait_ack(param_1,4);
  }
  check_kernel_call_success_10459d88(param_1 + 6);
  return bVar2;
}

/* @k10d usb_host_channel_is_locked @ 0x10482d5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 176_key_screen_registry (address-natural: after usb_host_channel_write 0x10482d06)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t usb_host_channel_is_locked(int param_1)

{
  return *(uint8_t *)(param_1 + 0x28);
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
uint32_t usb_host_channel_on_transfer(int *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = (((vtbl_entry*)(*param_1))[10].fn)((int)((vtbl_entry*)(*param_1))[10].adj + (int)param_1,param_2,param_3);
  uVar3 = 0x82;
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_3 + 0x859);
    if (cVar1 == '\x01') {
      uVar3 = usb_host_channel_on_open_ack(param_1,param_3);
    }
    else if (cVar1 == '\0') {
      uVar3 = usb_host_channel_fill_write_hdr(param_1,param_3);
    }
    else if (cVar1 == 0xff) {
      uVar3 = usb_host_channel_on_close_ack(param_1);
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
uint32_t usb_host_channel_lock(int param_1)

{
  *(uint8_t *)(param_1 + 0x28) = 1;
  eventflag_clr_flg((uint32_t *)(param_1 + 0x20),(uint)(3));
  return 1;
}

/* @k10d usb_host_channel_unlock @ 0x10482dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t usb_host_channel_unlock(void *param_1)

{
  *(uint8_t *)((int)param_1 + 0x28) = 0;
  eventflag_clr_flg((uint32_t *)((int)param_1 + 0x20),(uint)(3));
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
uint32_t usb_host_channel_on_open_ack(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  if (*(int *)((int)param_1 + 0x14) == 0) {
    uVar1 = 0x80;
  }
  else {
    set_flg_obj((uint32_t *)((int)param_1 + 0x20),
                settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_2), 0) == 0 ? 0x1 : 0x2);
    usb_host_channel_clear_pending((int)param_1);
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d usb_host_channel_fill_write_hdr @ 0x10482e40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t usb_host_channel_fill_write_hdr(void *param_1,int param_2)

{
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), *(uint32_t *)((int)param_1 + 0x14), 1);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), *(uint32_t *)((int)param_1 + 0xc), 2);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_2), *(uint32_t *)((int)param_1 + 0x10), 3);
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
uint32_t usb_host_channel_on_close_ack(void *param_1)

{
  set_flg_obj((uint32_t *)((int)param_1 + 0x20), 0x2);
  usb_host_channel_clear_pending((int)param_1);
  *(uint8_t *)((int)param_1 + 0x28) = 0;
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
void usb_host_channel_set_pending(void *param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)((int)param_1 + 0xc) = param_2;
  *(uint32_t *)((int)param_1 + 0x10) = param_3;
  return;
}

/* @k10d usb_host_channel_clear_pending @ 0x10482eb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void usb_host_channel_clear_pending(int param_1)

{
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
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

bool usb_host_channel_wait_ack(void *param_1,uint32_t param_2)

{
  uint uStack_c;
  
  *(uint32_t *)((int)param_1 + 0x14) = param_2;
  uStack_c = 0;
  eventflag_wai_flg((uint32_t *)((int)param_1 + 0x20),3,&uStack_c,_DAT_105a2af0/*ROM*/);
  eventflag_clr_flg((uint32_t *)((int)param_1 + 0x20),uStack_c);
  return (uStack_c & 2) == 0;
}
