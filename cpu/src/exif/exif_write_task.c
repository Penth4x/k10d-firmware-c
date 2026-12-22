/* ---------------------------------------------------------------------------
 * exif_write_task.c — ExifWriteTask (cls_105b63b0, 0x58 bytes: async EXIF/TIFF packing worker task & DcfReplyBuf dispatcher), 14 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_handle_mgr.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "dcf_reply_buf.h"
#include "exif_packer_base.h"
#include "exif_write_task.h"

/* @k10d exif_write_task_new @ 0x104a2bf8
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105b63b0; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b63b0 (vtable 0x105b63b0, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105b63b0; returns param_1
 * @end */
ExifWriteTask *exif_write_task_new(ExifWriteTask *self)

{
  int iVar1;
  int iVar2;
  
  if ((self != (ExifWriteTask *)0x0) ||
     (self = (ExifWriteTask *)heap_alloc((void *)sizeof(ExifWriteTask)), self != (ExifWriteTask *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(&self->vtable));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(&self->vtable_reply));
    rtos_msg_task_new((RtosMsgTask *)(&self->base_105a2b50));
    self->vtable = 0x105b63b0/*ROM*/;
    self->vtable_reply = 0x105b63e8/*ROM*/;
    self->vtable_task = 0x105b6400/*ROM*/;
    self->default_packer = (ExifPackerBase *)0x0;
    dcf_reply_buf_new(&self->reply_buf);
    self->cur_msg = (void *)0x0;
    iVar2 = 1;
    iVar1 = 0;
    do {
      *(uint32_t *)((char *)self->packers + iVar1) = 0;
      *(uint32_t *)((char *)self->packers + iVar1 + 4) = 0;
      *(uint32_t *)((char *)self->packers + iVar1 + 8) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0xc;
    } while (-1 < iVar2);
  }
  return self;
}

/* @k10d exif_write_task_delete @ 0x104a2c90
 * name: verified (structural evidence: stores vtable 0x105b63b0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b63b0 (vtable 0x105b63b0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b63b0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_write_task_delete(ExifWriteTask *self, uint flags)

{
  if (self != (ExifWriteTask *)0x0) {
    self->vtable = 0x105b63b0/*ROM*/;
    self->vtable_reply = 0x105b63e8/*ROM*/;
    self->vtable_task = 0x105b6400/*ROM*/;
    dcf_reply_buf_delete(&self->reply_buf, 2);
    rtos_msg_task_delete((RtosMsgTask *)(&self->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&self->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&self->base_1059e4e0),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d exif_write_task_init @ 0x104a2d04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_write_task_init(ExifWriteTask *self)

{
  int iVar1;
  int iVar2;
  uint32_t uVar1;
  
  rtos_task_alloc_and_create((RtosTask *)(&self->base_105a2b50.base_105a2c1c),0x15,0x1000,4);
  iVar2 = (int)(exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)0x0)));
  self->default_packer = (ExifPackerBase *)(uintptr_t)iVar2;
  uVar1 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[2].fn)(iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[2].adj,0);
  iVar1 = 1;
  iVar2 = 0;
  do {
    *(ExifPackerBase **)((char *)self->packers + iVar2) = self->default_packer;
    *(ExifPackerBase **)((char *)&self->packers[1] + iVar2) = self->default_packer;
    *(ExifPackerBase **)((char *)&self->packers[2] + iVar2) = self->default_packer;
    iVar1 = iVar1 + -1;
    iVar2 = iVar2 + 0xc;
  } while (-1 < iVar1);
  return uVar1;
}

/* @k10d exif_write_task_start @ 0x104a2d72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_start(ExifWriteTask *self)

{
  int iVar1;
  
  iVar1 = (int)self->default_packer->vtable;
  (((vtbl_entry*)(iVar1))[3].fn)((int)(uintptr_t)self->default_packer + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  return;
}

/* @k10d exif_write_task_stop @ 0x104a2d92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_stop(ExifWriteTask *self)

{
  int iVar1;
  
  iVar1 = (int)self->default_packer->vtable;
  (((vtbl_entry*)(iVar1))[4].fn)((int)(uintptr_t)self->default_packer + (int)((vtbl_entry*)(iVar1))[4].adj);
  iVar1 = (int)(uintptr_t)self->default_packer;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x1c) + 8) + iVar1,3);
  }
  return;
}

/* @k10d exif_write_task_noop @ 0x104a2dd2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after exif_write_task_stop 0x104a2d92)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_write_task_noop(void)

{
  return 0;
}

/* @k10d exif_write_task_register_packer @ 0x104a2dd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 206_settings_registry (address-natural: after exif_write_task_stop 0x104a2d92)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_write_task_register_packer(ExifWriteTask *self, int slot, void *packer)

{
  self->packers[slot] = packer;
  return 1;
}

/* @k10d exif_write_task_post_capture @ 0x104a2de4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a small struct, initializes its fields from parameters, and registers it with
 *   an object.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   pooled structure. Writes param_2 to offset 8, zero to offset 4, and the address of
 *   param_3 to offset 0xc (via a double pointer dereference). Finally, calls
 *   rtos_msg_task_send with param_1 + 8, likely registering the new structure or updating a
 *   list within the object pointed to by param_1. The caller is a virtual method,
 *   suggesting this is part of an object-oriented event or message creation pattern.
 * @end */
void exif_write_task_post_capture(ExifWriteTask *self, uint32_t param_2, uint32_t param_3)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0;
  **(uint32_t **)(iVar1 + 0xc) = param_3;
  rtos_msg_task_send((RtosMsgTask *)((int)(uintptr_t)&self->base_105a2b50), (void *)iVar1, 0x2);
  return;
}

/* @k10d exif_write_task_post_reencode @ 0x104a2e20
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a small event structure, initializes its fields from arguments, and enqueues
 *   it via a callee.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   pooled structure. Writes param_2 to offset 8, the constant 1 to offset 4, and param_3
 *   to the location pointed to by the pointer at offset 0xc. Finally, calls
 *   rtos_msg_task_send with param_1 + 8, likely to add the event to a queue or list
 *   associated with param_1. The specific role of the event (e.g., camera subsystem) is not
 *   determinable from the pseudocode alone.
 * @end */
void exif_write_task_post_reencode(ExifWriteTask *self, uint32_t param_2, void *param_3)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 1;
  **(uint32_t **)(iVar1 + 0xc) = (uint32_t)param_3;
  rtos_msg_task_send((RtosMsgTask *)((int)(uintptr_t)&self->base_105a2b50), (void *)iVar1, 0x2);
  return;
}

/* @k10d exif_write_task_get_hdr_size @ 0x104a2e5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_get_hdr_size(ExifWriteTask *self, int slot)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)exif_write_task_get_packer(self, slot);
  (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[7].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[7].adj);
  return;
}

/* @k10d exif_write_task_on_msg @ 0x104a2e78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_on_msg(ExifWriteTask *self, int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  dcf_reply_buf_reset(&self->reply_buf);
  self->cur_msg = (void *)(uintptr_t)param_2;
  uVar2 = 0;
  if (*(int *)(param_2 + 4) == 0) {
    uVar2 = 0x42000;
    exif_write_task_handle_capture(self);
  }
  else if (*(int *)(param_2 + 4) == 1) {
    uVar2 = 0x42001;
    exif_write_task_handle_reencode(self);
  }
  piVar1 = *(int **)((int)(int)(uintptr_t)self->cur_msg + 8);
  iVar3 = *piVar1;
  (((vtbl_entry*)(iVar3))[2].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,uVar2,(uint32_t *)&self->reply_buf);
  free_object_if_flag_set_1052107a((void *)((int)(uintptr_t)self->cur_msg),(uint)(3));
  self->cur_msg = (void *)0x0;
  return;
}

/* @k10d exif_write_task_handle_capture @ 0x104a2ef0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_handle_capture(ExifWriteTask *self)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  int *piVar4;
  
  piVar4 = (int *)**(uint32_t **)((int)(uintptr_t)self->cur_msg + 0xc);
  uVar3 = *(uint32_t *)(*piVar4 + 4);
  piVar1 = (int *)exif_write_task_get_packer(self,uVar3);
  *piVar1 = (int)(uintptr_t)&self->vtable_reply;
  iVar2 = (int)(uintptr_t)exif_write_task_get_packer(self,uVar3);
  iVar2 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[5].fn)
                    (iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[5].adj,piVar4);
  if (iVar2 == 0) {
    if ((char)self->reply_buf.flag_10 == '\0') {
      *(uint8_t *)(*piVar4 + 0x18) = 1;
      self->reply_buf.status = 1;
    }
    else {
      self->reply_buf.status = 2;
    }
  }
  else {
    self->reply_buf.status = 0;
  }
  return;
}

/* @k10d exif_write_task_handle_reencode @ 0x104a2f5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_handle_reencode(ExifWriteTask *self)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  
  puVar4 = (uint32_t *)**(uint32_t **)((int)(uintptr_t)self->cur_msg + 0xc);
  uVar3 = *puVar4;
  piVar1 = (int *)exif_write_task_get_packer(self,uVar3);
  *piVar1 = (int)(uintptr_t)&self->vtable_reply;
  iVar2 = (int)(uintptr_t)exif_write_task_get_packer(self,uVar3);
  iVar2 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[6].fn)
                    (iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[6].adj,puVar4);
  if (iVar2 == 0) {
    if ((char)self->reply_buf.flag_10 == '\0') {
      *(uint8_t *)(puVar4[1] + 0x18) = 1;
      self->reply_buf.status = 1;
    }
    else {
      self->reply_buf.status = 2;
    }
  }
  else {
    self->reply_buf.status = 0;
  }
  return;
}

/* @k10d exif_write_task_get_packer @ 0x104a2fca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a struct at a fixed offset or from an array indexed by
 *   param_2.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If param_2 is -1,
 *   it reads the 32-bit value at offset 0x3c from the base pointer. Otherwise, it reads the
 *   32-bit value at offset 0x24 plus 4 times param_2. It returns this value in r4. No
 *   callees are involved, and the specific data structure is not identifiable from the
 *   pseudocode alone.
 * @end */
void *exif_write_task_get_packer(ExifWriteTask *self, int slot)

{
  void *uVar1;
  
  if (slot == -1) {
    uVar1 = (void *)self->default_packer;
  }
  else {
    uVar1 = self->packers[slot];
  }
  return uVar1;
}
