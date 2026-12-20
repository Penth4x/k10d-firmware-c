/* ---------------------------------------------------------------------------
 * dcf_host_handler.c — DcfHostHandler (vtable 0x105aaa50, 0x64 bytes, derives DcfReqHandler + Task: tether/host DCF request handler), 23 functions (Unit 168)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_req_handler.h"
#include "fat_drive_desc.h"
#include "settings_snapshot.h"
#include "dcf_host_handler.h"

/* @k10d dcf_host_handler_new @ 0x1047ca90
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105aaa50; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaa50 (vtable 0x105aaa50, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105aaa50; returns param_1
 * @end */
uint32_t * dcf_host_handler_new(cls_105aaa50 *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)100), param_1 != (uint32_t *)0x0)) {
    cls_1059e4b0_new((cls_1059e4b0 *)param_1);
    dcf_req_handler_new((DcfReqHandler *)(param_1 + 1));
    cls_105a2b50_new((cls_105a2b50 *)(param_1 + 2));
    *param_1 = 0x105aaa50/*ROM*/;
    param_1[1] = 0x105aaac0/*ROM*/;
    param_1[6] = 0x105aab98/*ROM*/;
    param_1[9] = 0xffffffff;
    param_1[10] = 0;
    alloc_and_zero_20_bytes(param_1 + 0xb);
    param_1[0x10] = 0;
    fat_drive_desc_new((FatDriveDesc *)(uintptr_t)(param_1 + 0x11));
    alloc_and_init_small_object(param_1 + 0x13);
    param_1[0x18] = 0xffffffff;
  }
  return param_1;
}

/* @k10d dcf_host_handler_delete @ 0x1047cb2a
 * name: verified (structural evidence: stores vtable 0x105aaa50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aaa50 (vtable 0x105aaa50): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aaa50 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_host_handler_delete(cls_105aaa50 *param_1, uint param_2)

{
  if (param_1 != (cls_105aaa50 *)0x0) {
    param_1->field_0x0 = 0x105aaa50/*ROM*/;
    param_1->field_0x4 = 0x105aaac0/*ROM*/;
    param_1->field_0x18 = 0x105aab98/*ROM*/;
    destroy_and_maybe_free_object(((char *)param_1 + 0x4c),2);
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(((char *)param_1 + 0x44)), 2);
    free_heap_if_flagged_10482f3c(((char *)param_1 + 0x2c),2);
    cls_105a2b50_delete((cls_105a2b50 *)(void *)((char *)param_1 + 0x8),0);
    dcf_req_handler_delete((DcfReqHandler *)&param_1->base_105aacd8,0);
    reset_vtable_and_free_if_flagged_10428202(&param_1->base_1059e4b0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dcf_host_handler_init @ 0x1047cbba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a value at offset 0x28 of an object and returns whether a helper call on offset
 *   8 succeeds.
 * summary:
 *   The function writes the 32-bit value pointed to by param_2 into the object at param_1 +
 *   0x28. It then calls alloc_pool_and_init_task with the pointer at param_1 + 8, and
 *   constants 0x14, 0x800, and 4. The return value is true if alloc_pool_and_init_task
 *   returns a positive integer. The role of alloc_pool_and_init_task is not established, so
 *   the specific subsystem is unknown.
 * @end */
bool dcf_host_handler_init(cls_105aaa50 *param_1,uint32_t *param_2)

{
  int iVar1;
  
  param_1->field_0x28 = *param_2;
  iVar1 = alloc_pool_and_init_task(&param_1->base_105a2c1c,0x14,0x800,4);
  return 0 < iVar1;
}

/* @k10d dcf_host_handler_start @ 0x1047cbe2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of default values into a 0x64-byte object structure.
 * summary:
 *   The function takes a pointer to an object and initializes specific byte and word fields
 *   at offsets 0x44 through 0x58. It sets several bytes to 0 or 1, and writes 0xffffffff
 *   and 0x8000 to 32-bit fields. It returns 1. No callees are present, and the specific
 *   meaning of the fields is not determinable from the pseudocode alone.
 * @end */
uint32_t dcf_host_handler_start(cls_105aaa50 *param_1)

{
  param_1->field_0x46 = 0;
  param_1->field_0x45 = 1;
  param_1->field_0x47 = 1;
  param_1->field_0x48 = 0;
  param_1->field_0x44 = 1;
  param_1->field_0x49 = 0;
  param_1->field_0x54 = 0x8000;
  param_1->field_0x50 = 0xffffffff;
  param_1->field_0x4c = 0xffffffff;
  param_1->field_0x58 = 1;
  return 1;
}

/* @k10d dcf_host_handler_stop @ 0x1047cc1e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 168_settings_manager (address-natural: after dcf_host_handler_start 0x1047cbe2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dcf_host_handler_stop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dcf_host_handler_flush @ 0x1047cc20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_flush(cls_105aaa50 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x28;
  (((vtbl_entry*)(iVar1))[10].fn)((int)param_1->field_0x28 + (int)((vtbl_entry*)(iVar1))[10].adj);
  return;
}

/* @k10d dcf_host_handler_dispatch_write @ 0x1047cc3c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on the object and, if non-zero, dispatches to one of three helpers
 *   based on a byte at param_3+0x859.
 * summary:
 *   Performs a Cfront virtual call to slot 2 of the object (vtable offset 0x14, this-
 *   adjustment from 0x10). If the result is non-zero, it reads a signed char at
 *   param_3+0x859 and branches: 0 calls dcf_host_handler_write_header, 1 calls
 *   dcf_host_handler_write_chunk, -1 calls dcf_host_handler_write_tail, otherwise
 *   returns 0x81. It then calls dcf_host_handler_post_write with param_1 and param_3 before
 *   returning the helper's result or the default 0x82. The callees are unnamed, so the
 *   specific camera subsystem is not determinable from this code alone.
 * @end */
uint32_t dcf_host_handler_dispatch_write(cls_105aaa50 *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint32_t uVar3;
  
  iVar2 = (((vtbl_entry*)(param_1->field_0x0))[2].fn)
                    ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[2].adj,param_2,param_3);
  uVar3 = 0x82;
  if (iVar2 != 0) {
    cVar1 = *(char *)(param_3 + 0x859);
    if (cVar1 == '\0') {
      uVar3 = dcf_host_handler_write_header((int)param_1,param_2,param_3);
    }
    else if (cVar1 == '\x01') {
      uVar3 = dcf_host_handler_write_chunk((int)param_1,param_2,param_3);
    }
    else if (cVar1 == 0xff) {
      uVar3 = dcf_host_handler_write_tail((int)param_1,param_2,param_3);
    }
    else {
      uVar3 = 0x81;
    }
    dcf_host_handler_post_write((uint32_t)(param_1),param_3);
  }
  return uVar3;
}

/* @k10d dcf_host_handler_cmd_open @ 0x1047cca4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure via a helper and initializes its fields with the provided
 *   parameters.
 * summary:
 *   Calls alloc_dynamic_array_header with arguments 0 and 1 to obtain a pointer to a newly
 *   allocated or retrieved object. Writes param_2 to offset 8, 0 to offset 4, and the
 *   address of param_3 to offset 0xc of the allocated object. Finally, calls
 *   reg_framework_send with param_1 + 8 as an argument.
 * @end */
void dcf_host_handler_cmd_open(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3)

{
  int *pIVar1;
  
  pIVar1 = alloc_dynamic_array_header(0,1);
  *(uint32_t *)((int)pIVar1 + 8) = param_2;
  *(uint32_t *)((int)pIVar1 + 4) = 0;
  **(uint32_t **)((int)pIVar1 + 0xc) = param_3;
  reg_framework_send((int)&param_1->field_0x8, (void *)pIVar1, 0x2);
  return;
}

/* @k10d dcf_host_handler_cmd_close @ 0x1047cce0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, initializes its fields with param_2
 *   and param_3, and calls reg_framework_send on param_1+8.
 * summary:
 *   The function calls alloc_dynamic_array_header(0,1) to obtain a pointer, then writes
 *   param_2 to offset 8, the constant 1 to offset 4, and param_3 to the location pointed to
 *   by the pointer at offset 0xc. Finally, it calls reg_framework_send with param_1+8 as
 *   the argument. The specific subsystem is not identifiable from the provided pseudocode
 *   and unknown callees.
 * @end */
void dcf_host_handler_cmd_close(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3)

{
  int * iVar1;
  
  iVar1 = alloc_dynamic_array_header(0,1);
  *(uint32_t *)((int)iVar1 + 8) = param_2;
  *(uint32_t *)((int)iVar1 + 4) = 1;
  **(uint32_t **)((int)iVar1 + 0xc) = param_3;
  reg_framework_send((int)&param_1->field_0x8, (void *)iVar1, 0x2);
  return;
}

/* @k10d dcf_host_handler_cmd_get_drive @ 0x1047cd1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a structure, initializes its fields with parameters, and calls a notification
 *   function.
 * summary:
 *   Calls alloc_dynamic_array_header to obtain a pointer, then writes param_2 to offset 8,
 *   the constant 2 to offset 4, and param_4 to the location pointed to by the pointer at
 *   offset 0xc. Finally, calls reg_framework_send with param_1 + 8 as the argument. The
 *   specific subsystem is not identifiable from the provided information.
 * @end */
void dcf_host_handler_cmd_get_drive(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *pVar1;
  
  pVar1 = alloc_dynamic_array_header(0,1);
  *(uint32_t *)((int)pVar1 + 8) = param_2;
  *(uint32_t *)((int)pVar1 + 4) = 2;
  **(uint32_t **)((int)pVar1 + 0xc) = param_4;
  reg_framework_send((int)&param_1->field_0x8, (void *)pVar1, 0x2);
  return;
}

/* @k10d dcf_host_handler_cmd_get_vol @ 0x1047cd58
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a struct via alloc_dynamic_array_header, fills its fields with the given
 *   parameters, and passes a pointer to reg_framework_send.
 * summary:
 *   The function calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly
 *   allocated or retrieved structure. It then writes param_2 to offset 8, the constant 3 to
 *   offset 4, and param_4 to the location pointed to by the pointer at offset 0xc. Finally,
 *   it calls reg_framework_send with param_1 + 8 as the argument. The specific roles of the
 *   parameters and the subsystem are not determinable from the provided pseudocode and
 *   unknown callees.
 * @end */
void dcf_host_handler_cmd_get_vol(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  
  iVar1 = (uintptr_t)(alloc_dynamic_array_header(0,1));
  *(uint32_t *)(iVar1 + 8) = param_2;
  *(uint32_t *)(iVar1 + 4) = 3;
  **(uint32_t **)(iVar1 + 0xc) = param_4;
  reg_framework_send((int)&param_1->field_0x8, (void *)iVar1, 0x2);
  return;
}

/* @k10d dcf_host_handler_lock @ 0x1047cd94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_lock(cls_105aaa50 *param_1)

{
  set_flag_and_call_helper_10482dbc(param_1->field_0x28);
  return;
}

/* @k10d dcf_host_handler_unlock @ 0x1047cda6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single function on an object field at offset 0x28.
 * summary:
 *   The function dereferences param_1, reads the pointer stored at offset 0x28, and passes
 *   it as the sole argument to clear_flag_and_call_helper_10482dda. It acts as a thin
 *   wrapper or thunk for a specific operation on a sub-object. No other side effects or
 *   state modifications are visible in the pseudocode.
 * @end */
void dcf_host_handler_unlock(cls_105aaa50 *param_1)

{
  clear_flag_and_call_helper_10482dda((char*)(param_1) ->field_0x28);
  return;
}

/* @k10d dcf_host_handler_on_msg @ 0x1047cdb8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a mode ID, selects a handler based on a state value, and dispatches a virtual
 *   event with a computed code.
 * summary:
 *   The function writes param_2 to offset 0x40 of the object and calls
 *   initialize_struct_header on offset 0x2c. It reads a state value from the object pointed
 *   to by param_2 and selects one of four helper functions
 *   (dcf_host_handler_do_open, dcf_host_handler_do_close,
 *   dcf_host_handler_do_get_drive, dcf_host_handler_do_get_vol) along with a specific code
 *   (0x10000, 0x10002, 0x10036, 0x1000f). It then performs a virtual call (slot 2) on an
 *   object retrieved from the state pointer, passing the computed code and the object's
 *   offset 0x2c. Finally, it calls free_object_if_flag_set_1052107a with argument 3 and
 *   clears the pointer at offset 0x40.
 * @end */
void dcf_host_handler_on_msg(cls_105aaa50 *param_1,uint32_t param_2)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  
  param_1->field_0x40 = param_2;
  initialize_struct_header(&param_1->field_0x2c);
  iVar1 = *(int *)(param_1->field_0x40 + 4);
  uVar3 = 0;
  if (iVar1 == 0) {
    uVar3 = 0x10000;
    dcf_host_handler_do_open((int)(param_1));
  }
  else if (iVar1 == 1) {
    uVar3 = 0x10002;
    dcf_host_handler_do_close((int)(param_1));
  }
  else if (iVar1 == 2) {
    uVar3 = 0x10036;
    dcf_host_handler_do_get_drive((int)(param_1));
  }
  else if (iVar1 == 3) {
    uVar3 = 0x1000f;
    dcf_host_handler_do_get_vol((int)(param_1));
  }
  piVar2 = *(int **)(param_1->field_0x40 + 8);
  iVar1 = *piVar2;
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)piVar2 + (int)((vtbl_entry*)(iVar1))[2].adj,uVar3,&param_1->field_0x2c);
  free_object_if_flag_set_1052107a((char*)(param_1) ->field_0x40,3);
  param_1->field_0x40 = 0;
  return;
}

/* @k10d dcf_host_handler_write_header @ 0x1047ce52
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on an object pointer using a vtable offset of 0x5c.
 * summary:
 *   The function calls three helper functions (settings_snap_set_header_b,
 *   dcf_host_handler_map_media_type, settings_snap_set_word) with the input parameters.
 *   It then dereferences a pointer at offset 0x28 of param_1 to obtain a vtable pointer and
 *   invokes the virtual method at offset 0x5c (slot 11) with param_2 and param_3 as
 *   arguments. The return value of the virtual call is returned to the caller.
 * @end */
uint32_t dcf_host_handler_write_header(int param_1,uint32_t param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 4);
  uVar1 = dcf_host_handler_map_media_type(param_1);
  settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar1, 0);
  iVar2 = **(int **)(param_1 + 0x28);
  uVar1 = (((vtbl_entry*)(iVar2))[11].fn)
                    ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar2))[11].adj,param_2,param_3)
  ;
  return uVar1;
}

/* @k10d dcf_host_handler_write_chunk @ 0x1047ce9a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 11 of an object referenced at offset 0x28 of param_1.
 * summary:
 *   The function dereferences param_1+0x28 to obtain an object pointer, then performs a
 *   Cfront-style virtual call to slot 11 (offset 0x5c) using the this-adjustment stored at
 *   offset 0x58. It returns the result of that virtual call. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */
uint32_t dcf_host_handler_write_chunk(int param_1, uint32_t param_2, int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x28);
  uVar1 = (((vtbl_entry*)(iVar2))[11].fn)
                    ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar2))[11].adj,param_2,param_3);
  return uVar1;
}

/* @k10d dcf_host_handler_write_tail @ 0x1047ceb6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual method slot 11 of an object referenced at offset 0x28 of param_1 and
 *   returns the result.
 * summary:
 *   The function dereferences param_1+0x28 to obtain an object pointer, then performs a
 *   Cfront-style virtual call to slot 11 (offset 0x5c) using the this-adjustment stored at
 *   offset 0x58. It returns the value produced by that virtual call. No specific camera
 *   subsystem behavior is evident from the pseudocode alone.
 * @end */
uint32_t dcf_host_handler_write_tail(int param_1, uint32_t param_2, int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x28);
  uVar1 = (((vtbl_entry*)(iVar2))[11].fn)
                    ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar2))[11].adj,param_2,param_3);
  return uVar1;
}

/* @k10d dcf_host_handler_do_open @ 0x1047ced2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object pointer and updates associated state fields based
 *   on the result.
 * summary:
 *   The function dereferences a pointer at param_1 + 0x28 to access a vtable, then calls
 *   virtual slot 4 (offset 0x2c) with a this-adjustment. It stores the return value in a
 *   local stack variable and writes it to a memory location derived from param_1 + 0x40. It
 *   sets a flag at param_1 + 0x2c to 1 if the call returned 0, else 0. It calls
 *   copy_null_terminated_string with a pointer offset by 0x19 and 0, then updates an index
 *   field at param_1 + 0x28 + 4.
 * @end */
void dcf_host_handler_do_open(int param_1)

{
  uint32_t *puVar1;
  int iVar2;
  uint32_t uStack_c;
  
  puVar1 = (uint32_t *)**(int **)(*(int *)(param_1 + 0x40) + 0xc);
  *(uint32_t *)(param_1 + 0x60) = puVar1[1];
  uStack_c = 0;
  iVar2 = **(int **)(param_1 + 0x28);
  iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                    ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar2))[5].adj,0,0,&uStack_c);
  if (iVar2 == 0) {
    *(uint32_t *)(param_1 + 0x2c) = 1;
  }
  else {
    *(uint32_t *)(param_1 + 0x2c) = 0;
  }
  copy_null_terminated_string((char *)((int)puVar1 + 0x19),(void *)0x0);
  *puVar1 = uStack_c;
  if (*(int *)(param_1 + 0x28) == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x28) + 4;
  }
  puVar1[4] = iVar2;
  return;
}

/* @k10d dcf_host_handler_do_close @ 0x1047cf4e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object referenced at offset 0x28 and stores the boolean
 *   result at offset 0x2c.
 * summary:
 *   The function dereferences a pointer at param_1 + 0x28 to obtain a sub-object. It then
 *   performs a virtual call using the vtable entry at offset 0x34 of that sub-object,
 *   passing a this-adjusted pointer and a value derived from param_1 + 0x40. The integer
 *   return value is converted to a boolean (1 if zero, 0 otherwise) and written to param_1
 *   + 0x2c. No specific camera subsystem behavior is evident from the pseudocode alone.
 * @end */
void dcf_host_handler_do_close(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x28);
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                    ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar1))[6].adj,
                     *(uint32_t *)**(uint32_t **)(*(int *)(param_1 + 0x40) + 0xc));
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x2c) = 1;
  }
  else {
    *(uint32_t *)(param_1 + 0x2c) = 0;
  }
  return;
}

/* @k10d dcf_host_handler_do_get_drive @ 0x1047cf92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_do_get_drive(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = **(int **)(*(int *)(param_1 + 0x40) + 0xc);
  iVar2 = 6;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_1 + 0x44);
  } while (iVar2 != 0);
  *(uint32_t *)(param_1 + 0x2c) = 0;
  return;
}

/* @k10d dcf_host_handler_do_get_vol @ 0x1047cfb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 16-byte block from an object's offset 0x4c into a target object's offset 0x10
 *   and clears a flag.
 * summary:
 *   The function dereferences a pointer chain from param_1+0x40 to find a target object. It
 *   then copies four 32-bit words (16 bytes) from param_1+0x4c to the target object
 *   starting at offset 0x10. Finally, it writes 0 to param_1+0x2c. No callees are used, and
 *   the specific data structures are not identified.
 * @end */
void dcf_host_handler_do_get_vol(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = **(int **)(*(int *)(param_1 + 0x40) + 0xc);
  iVar2 = 0x14;
  do {
    iVar2 = iVar2 + -4;
    *(uint32_t *)(iVar2 + iVar1) = *(uint32_t *)(iVar2 + param_1 + 0x4c);
  } while (iVar2 != 0);
  *(uint32_t *)(param_1 + 0x2c) = 0;
  return;
}

/* @k10d dcf_host_handler_map_media_type @ 0x1047cfd6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_host_handler_map_media_type(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  switch(*(uint32_t *)(param_1 + 0x60)) {
  case 0:
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 4;
    break;
  case 3:
    uVar1 = 5;
    break;
  case 4:
    uVar1 = 0;
    break;
  case 5:
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d dcf_host_handler_post_write @ 0x1047d008
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   An empty function that immediately returns, likely a placeholder virtual method.
 * summary:
 *   The function contains only a return statement and performs no operations. It is called
 *   as virtual method slot 3 of class cls_105aaa50. No side effects or data access are
 *   observed.
 * @end */
uint32_t dcf_host_handler_post_write(uint32_t param_x0, uint32_t param_x1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
