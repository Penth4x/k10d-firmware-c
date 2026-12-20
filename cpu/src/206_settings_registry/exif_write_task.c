/* ---------------------------------------------------------------------------
 * exif_write_task.c — ExifWriteTask (cls_105b63b0, 0x58 bytes: async EXIF/TIFF packing worker task & DcfReplyBuf dispatcher), 14 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
uint32_t * exif_write_task_new(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x58), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    cls_1059e478_new(param_1 + 1);
    cls_105a2b50_new((cls_105a2b50 *)(param_1 + 2));
    *param_1 = 0x105b63b0/*ROM*/;
    param_1[1] = 0x105b63e8/*ROM*/;
    param_1[6] = 0x105b6400/*ROM*/;
    param_1[0xf] = 0;
    dcf_reply_buf_new((DcfReplyBuf *)(param_1 + 0x10));
    param_1[0x15] = 0;
    iVar2 = 1;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)param_1 + iVar1 + 0x24) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x28) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x2c) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0xc;
    } while (-1 < iVar2);
  }
  return param_1;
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
void exif_write_task_delete(cls_105b63b0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b63b0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b63b0/*ROM*/);
    param_1->field_0x4 = 0x105b63e8/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105b6400/*ROM*/);
    dcf_reply_buf_delete((DcfReplyBuf *)&param_1->field_0x40,2);
    cls_105a2b50_delete(&param_1->base_105a2b50,0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d exif_write_task_init @ 0x104a2d04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_write_task_init(cls_105b63b0 *param_1)

{
  int iVar1;
  int iVar2;
  uint32_t uVar1;
  
  alloc_pool_and_init_task(&param_1->base_105a2b50.base_105a2c1c,0x15,0x1000,4);
  iVar2 = (int)(exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)0x0)));
  param_1->field_0x3c = iVar2;
  uVar1 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[2].fn)(iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[2].adj,0);
  iVar1 = 1;
  iVar2 = 0;
  do {
    *(int *)((int)&param_1->field_0x24 + iVar2) = param_1->field_0x3c;
    *(int *)((int)&param_1->field_0x28 + iVar2) = param_1->field_0x3c;
    *(int *)((int)&param_1->field_0x2c + iVar2) = param_1->field_0x3c;
    iVar1 = iVar1 + -1;
    iVar2 = iVar2 + 0xc;
  } while (-1 < iVar1);
  return uVar1;
}

/* @k10d exif_write_task_start @ 0x104a2d72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_start(cls_105b63b0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x3c + 0x1c);
  (((vtbl_entry*)(iVar1))[3].fn)(param_1->field_0x3c + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  return;
}

/* @k10d exif_write_task_stop @ 0x104a2d92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_stop(cls_105b63b0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x3c + 0x1c);
  (((vtbl_entry*)(iVar1))[4].fn)(param_1->field_0x3c + (int)((vtbl_entry*)(iVar1))[4].adj);
  iVar1 = param_1->field_0x3c;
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
uint32_t exif_write_task_register_packer(int param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x24 + param_2 * 4) = param_3;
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
 *   reg_framework_send with param_1 + 8, likely registering the new structure or updating a
 *   list within the object pointed to by param_1. The caller is a virtual method,
 *   suggesting this is part of an object-oriented event or message creation pattern.
 * @end */
void exif_write_task_post_capture(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 0;
  **(uint32_t **)(iVar1 + 0xc) = param_3;
  reg_framework_send(param_1 + 8, (void *)iVar1, 0x2);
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
 *   reg_framework_send with param_1 + 8, likely to add the event to a queue or list
 *   associated with param_1. The specific role of the event (e.g., camera subsystem) is not
 *   determinable from the pseudocode alone.
 * @end */
void exif_write_task_post_reencode(int param_1,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  iVar1 = (int)alloc_dynamic_array_header(0,1);
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 1;
  **(uint32_t **)(iVar1 + 0xc) = (uint32_t)param_3;
  reg_framework_send(param_1 + 8, (void *)iVar1, 0x2);
  return;
}

/* @k10d exif_write_task_get_hdr_size @ 0x104a2e5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_get_hdr_size(uint32_t param_x0, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = exif_write_task_get_packer(param_x0, param_x1);
  (((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[7].fn)(iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 0x1c)))[7].adj);
  return;
}

/* @k10d exif_write_task_on_msg @ 0x104a2e78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_on_msg(cls_105b63b0 *param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  dcf_reply_buf_reset((DcfReplyBuf *)&param_1->field_0x40);
  param_1->field_0x54 = (uintptr_t)((void *)param_2);
  uVar2 = 0;
  if (*(int *)(param_2 + 4) == 0) {
    uVar2 = 0x42000;
    exif_write_task_handle_capture((int)(param_1));
  }
  else if (*(int *)(param_2 + 4) == 1) {
    uVar2 = 0x42001;
    exif_write_task_handle_reencode((int)(param_1));
  }
  piVar1 = *(int **)((int)param_1->field_0x54 + 8);
  iVar3 = *piVar1;
  (((vtbl_entry*)(iVar3))[2].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,uVar2,&param_1->field_0x40);
  free_object_if_flag_set_1052107a((void *)(param_1->field_0x54),(uint)(3));
  param_1->field_0x54 = (uintptr_t)((void *)0x0);
  return;
}

/* @k10d exif_write_task_handle_capture @ 0x104a2ef0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_handle_capture(int param_1)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  int *piVar4;
  
  piVar4 = (int *)**(uint32_t **)(*(int *)(param_1 + 0x54) + 0xc);
  uVar3 = *(uint32_t *)(*piVar4 + 4);
  piVar1 = (int *)exif_write_task_get_packer(param_1,uVar3);
  *piVar1 = param_1 + 4;
  iVar2 = exif_write_task_get_packer(param_1,uVar3);
  iVar2 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[5].fn)
                    (iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[5].adj,piVar4);
  if (iVar2 == 0) {
    if (*(char *)(param_1 + 0x50) == '\0') {
      *(uint8_t *)(*piVar4 + 0x18) = 1;
      *(uint32_t *)(param_1 + 0x40) = 1;
    }
    else {
      *(uint32_t *)(param_1 + 0x40) = 2;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x40) = 0;
  }
  return;
}

/* @k10d exif_write_task_handle_reencode @ 0x104a2f5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_write_task_handle_reencode(int param_1)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  
  puVar4 = (uint32_t *)**(uint32_t **)(*(int *)(param_1 + 0x54) + 0xc);
  uVar3 = *puVar4;
  piVar1 = (int *)exif_write_task_get_packer(param_1,uVar3);
  *piVar1 = param_1 + 4;
  iVar2 = exif_write_task_get_packer(param_1,uVar3);
  iVar2 = (((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[6].fn)
                    (iVar2 + ((vtbl_entry*)(*(int *)(iVar2 + 0x1c)))[6].adj,puVar4);
  if (iVar2 == 0) {
    if (*(char *)(param_1 + 0x50) == '\0') {
      *(uint8_t *)(puVar4[1] + 0x18) = 1;
      *(uint32_t *)(param_1 + 0x40) = 1;
    }
    else {
      *(uint32_t *)(param_1 + 0x40) = 2;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x40) = 0;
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
uint32_t exif_write_task_get_packer(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == -1) {
    uVar1 = *(uint32_t *)(param_1 + 0x3c);
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x24 + param_2 * 4);
  }
  return uVar1;
}
