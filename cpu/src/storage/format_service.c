/* ---------------------------------------------------------------------------
 * format_service.c — FormatService (vtable 0x105ab560, 0x30 bytes: dispatches volume format across FatNullFormatter / Fat16Formatter / SdCardFormatter), 10 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "dcf_reply_buf.h"
#include "drive_mount_table.h"
#include "fat16_formatter.h"
#include "fat_null_formatter.h"
#include "sd_card_formatter.h"
#include "fat_formatter.h"
#include "format_service.h"

/* @k10d format_service_new @ 0x10481ac6
 * name: verified (structural evidence: heap_alloc(0x30) when NULL; stores vtable 0x105ab560; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab560 (vtable 0x105ab560, 0x30 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x30) when NULL; stores vtable 0x105ab560; returns param_1
 * @end */
FormatService *format_service_new(FormatService *self)

{
  if ((self != (FormatService *)0x0) ||
     (self = (FormatService *)heap_alloc((void *)sizeof(FormatService)), self != (FormatService *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(&self->evt_vtable));
    self->vtable = 0x105ab560/*ROM*/;
    self->evt_vtable = 0x105ab590/*ROM*/;
    self->mount_table = (DriveMountTable *)0x0;
    self->listener = (void *)0x0;
    dcf_reply_buf_new((DcfReplyBuf *)self->reply_buf);
    self->null_fmt = (FatNullFormatter *)0x0;
    self->fat16_fmt = (void *)0x0;
    self->sd_fmt = (void *)0x0;
  }
  return self;
}

/* @k10d format_service_delete @ 0x10481b36
 * name: verified (structural evidence: stores vtable 0x105ab560 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab560 (vtable 0x105ab560): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab560 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void format_service_delete(FormatService *self, uint flags)

{
  if (self != (FormatService *)0x0) {
    self->vtable = 0x105ab560/*ROM*/;
    self->evt_vtable = 0x105ab590/*ROM*/;
    dcf_reply_buf_delete((DcfReplyBuf *)self->reply_buf,2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)&self->evt_vtable),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d format_service_init @ 0x10481b92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores a value from param_2 at offset 8 and initializes three object pointers at
 *   offsets 0xc, 0x10, and 0x14.
 * summary:
 *   The function writes the first word of param_2 to offset 8 of the object pointed to by
 *   param_1. It then calls three constructor functions (fat_null_formatter_new, fat16_formatter_new,
 *   sd_card_formatter_new) with a null argument and stores the resulting pointers at offsets
 *   0xc, 0x10, and 0x14 respectively. It returns 1 upon completion. The specific roles of
 *   the initialized sub-objects are not determinable from the provided pseudocode and
 *   callees.
 * @end */
uint32_t format_service_init(FormatService *self, uint32_t *mount_table_ptr)

{
  self->mount_table = (DriveMountTable *)(uintptr_t)*mount_table_ptr;
  self->null_fmt = fat_null_formatter_new((FatNullFormatter *)0x0);
  self->fat16_fmt = (void *)fat16_formatter_new((Fat16Formatter *)0x0);
  self->sd_fmt = (void *)sd_card_formatter_new((SdCardFormatter *)0x0);
  return 1;
}

/* @k10d format_service_start @ 0x10481bcc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_start(void)

{
  return 1;
}

/* @k10d format_service_stop @ 0x10481bd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void format_service_stop(FormatService *self)

{
  int iVar1;
  
  iVar1 = (int)self->null_fmt;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x30)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x30) + 8) + iVar1,3);
  }
  iVar1 = (int)self->fat16_fmt;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x30)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x30) + 8) + iVar1,3);
  }
  return;
}

/* @k10d format_service_on_event @ 0x10481c14
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Dispatches on a two-value selector, storing a parameter at offset 0x28 or calling a
 *   helper.
 * summary:
 *   Checks param_2 against 0x51000 and 0x51001. For 0x51000 it writes param_3 to
 *   *(param_1+0x28). For 0x51001 it calls format_service_notify_progress with param_1
 *   and param_3. Returns 0. This is virtual slot 5 of cls_105ab560.
 * @end */
uint32_t format_service_on_event(FormatService *self, int event_id, uint32_t value)

{
  if (event_id == 0x51000) {
    self->reply_buf[3] = value;
  }
  else if (event_id == 0x51001) {
    format_service_notify_progress(self, (int)value);
  }
  return 0;
}

/* @k10d format_service_run_format @ 0x10481c40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Stores a pointer in the object, initializes a sub-structure, and conditionally invokes
 *   a virtual method with a fixed parameter.
 * summary:
 *   The function writes param_2 to offset 0x18 of the object pointed to by param_1. It
 *   calls dcf_reply_buf_reset on the sub-structure at offset 0x1c and
 *   format_service_format_drive with param_3, using the result to set a flag at
 *   offset 0x1c to 1 or 0. If the pointer at offset 0x18 is non-null, it performs a virtual
 *   call to slot 2 (offset 0x14) with the value 0x50000 and the sub-structure pointer as
 *   arguments.
 * @end */
void format_service_run_format(FormatService *self, uint32_t listener, uint32_t drive_key)

{
  int *piVar1;
  int iVar2;
  uint32_t *puVar3;
  
  self->listener = (void *)(uintptr_t)listener;
  puVar3 = self->reply_buf;
  dcf_reply_buf_reset((DcfReplyBuf *)puVar3);
  iVar2 = format_service_format_drive(self, drive_key);
  if (iVar2 == 0) {
    *puVar3 = 1;
  }
  else {
    *puVar3 = 0;
  }
  piVar1 = (int *)self->listener;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x50000,puVar3);
  }
  return;
}

/* @k10d format_service_format_drive @ 0x10481c96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_format_drive(FormatService *self, uint32_t drive_key)

{
  struct {
    int iStack_18;
    int iStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;  /* +0x0e */
  } _cfg_18;
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar1 = drive_mount_table_get_dev(self->mount_table, (uint8_t *)(uintptr_t)drive_key);
  iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)(((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj + iVar1);
  if ((iVar2 == 0) ||
     (iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 4)))[10].adj + iVar1), iVar2 != 0)) {
    uVar3 = 0;
  }
  else {
    iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].fn)
                      (((vtbl_entry*)(*(int *)(iVar1 + 4)))[3].adj + iVar1,0);
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      _cfg_18.uStack_10 = *(uint32_t *)(iVar1 + 0x14);
      _cfg_18.uStack_c = *(uint16_t *)(iVar1 + 0x18);
      _cfg_18.uStack_a = *(uint16_t *)(iVar1 + 0x1a);
      _cfg_18.iStack_14 = (int)&self->evt_vtable;
      _cfg_18.iStack_18 = iVar1;
      uVar3 = format_service_get_formatter(self, *(int *)(iVar1 + 0x10));
      uVar3 = fat_formatter_format((FatFormatter *)(uintptr_t)((void*)(uVar3)), &_cfg_18.iStack_18);
    }
  }
  return uVar3;
}

/* @k10d format_service_notify_progress @ 0x10481d3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_notify_progress(FormatService *self, int delta)

{
  int *piVar1;
  uint32_t uVar2;
  
  self->reply_buf[0] = 3;
  self->reply_buf[2] = (uint32_t)((int)self->reply_buf[2] + delta);
  piVar1 = (int *)self->listener;
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
              ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0x50000,self->reply_buf);
  }
  return uVar2;
}

/* @k10d format_service_get_formatter @ 0x10481d78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t format_service_get_formatter(FormatService *self, int fs_kind)

{
  uint32_t uVar1;
  
  if (fs_kind == 0) {
    uVar1 = (uint32_t)(uintptr_t)self->sd_fmt;
  }
  else if (fs_kind == 1) {
    uVar1 = (uint32_t)(uintptr_t)self->fat16_fmt;
  }
  else {
    uVar1 = (uint32_t)(uintptr_t)self->null_fmt;
  }
  return uVar1;
}
