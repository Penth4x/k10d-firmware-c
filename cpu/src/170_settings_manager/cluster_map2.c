/* ---------------------------------------------------------------------------
 * cluster_map2.c — ClusterMap2 (vtable 0x105aae94, 0x18 bytes: ClusterMap + two u32 side arrays), 11 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map.h"
#include "cluster_map2.h"

/* @k10d cluster_map2_new @ 0x1047e0fe
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105aae94; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aae94 (vtable 0x105aae94, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105aae94; returns param_1
 * @end */
int cluster_map2_new(cls_105aae94 *param_1)

{
  if ((param_1 != (cls_105aae94 *)0x0) ||
     (param_1 = (cls_105aae94 *)heap_alloc((void *)0x18), (cls_105aaebc *)param_1 != (cls_105aaebc *)0x0)) {
    cluster_map_new((ClusterMap *)(uintptr_t)((cls_105aaebc *)param_1));
    ((cls_105aaebc *)param_1)->field_0xc = (uint32_t)&DAT_105aae94/*ROM*/;
    param_1->field_0x10 = 0x0;
    param_1->field_0x14 = 0x0;
  }
  return (int)(cls_105aaebc *)param_1;
}

/* @k10d cluster_map2_delete @ 0x1047e13e
 * name: verified (structural evidence: stores vtable 0x105aae94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aae94 (vtable 0x105aae94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aae94 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cluster_map2_delete(cls_105aae94 *param_1,uint param_2)

{
  if (param_1 != (cls_105aae94 *)0x0) {
    param_1->field_0xc = (uint32_t)&DAT_105aae94/*ROM*/;
    cluster_map_delete((ClusterMap *)(uintptr_t)(param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cluster_map2_alloc @ 0x1047e176
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates two memory blocks of size param_3*4 from the system heap and stores their
 *   pointers in the object at offsets 0x10 and 0x14.
 * summary:
 *   Checks a virtual method (slot 2 of base class) via cluster_map_alloc. If non-
 *   zero, allocates two blocks from the system heap using mempool_get_block with pool ID
 *   param_2 and size param_3<<2. Stores the first pointer at offset 0x10 and the second at
 *   offset 0x14 of the object passed in param_1. If either allocation fails, invokes a
 *   virtual method (slot 3, offset 0x1c) on the object at offset 0xc, likely for cleanup or
 *   error handling. Returns 1 on success, 0 on failure.
 * @end */
uint32_t cluster_map2_alloc(cls_105aae94 *param_1,int param_2,int param_3)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  
  uVar4 = 0;
  iVar1 = cluster_map_alloc((ClusterMap *)(uintptr_t)((cls_105aaebc *)param_1), param_2, (void *)param_3);
  if (iVar1 != 0) {
    pvVar2 = (void *)get_system_heap();
    uVar3 = mempool_get_block(pvVar2,(void *)(param_3 << 2),param_2);
    param_1->field_0x10 = uVar3;
    pvVar2 = (void *)get_system_heap();
    iVar1 = mempool_get_block(pvVar2,(void *)(param_3 << 2),param_2);
    param_1->field_0x14 = iVar1;
    if ((param_1->field_0x10 == 0) || (iVar1 == 0)) {
      (((vtbl_entry*)(param_1->field_0xc))[3].fn)
                ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0xc))[3].adj);
    }
    else {
      uVar4 = 1;
    }
  }
  return uVar4;
}

/* @k10d cluster_map2_release @ 0x1047e1ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases two heap-allocated blocks stored at offsets 0x10 and 0x14 of the given object.
 * summary:
 *   Calls the base class virtual method slot 3 (cluster_map_release) first, then uses
 *   get_system_heap and mempool_release_block to free the pointers stored at param_1+0x10
 *   and param_1+0x14. Returns 1. This is virtual slot 3 of cls_105aae94, which derives from
 *   cls_105aaebc.
 * @end */
uint32_t cluster_map2_release(cls_105aae94 *param_1)

{
  void *pvVar1;
  
  cluster_map_release((ClusterMap *)(uintptr_t)((cls_105aaebc *)param_1));
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x10);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,(char*)(param_1) ->field_0x14);
  return 1;
}

/* @k10d cluster_map2_clear @ 0x1047e22a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
bool cluster_map2_clear(cls_105aae94 *param_1)

{
  bool bVar1;
  
  bVar1 = cluster_map_clear((ClusterMap *)(uintptr_t)((cls_105aaebc *)param_1));
  if (bVar1) {
    fill_byte_array((char*)(param_1) ->field_0x10,0,param_1->field_0x4 << 2);
    fill_byte_array((char*)(param_1) ->field_0x14,0,param_1->field_0x4 << 2);
  }
  return bVar1;
}

/* @k10d cluster_map2_set_a @ 0x1047e270
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_3 to a computed offset in param_1 if cluster_map_get returns non-
 *   zero.
 * summary:
 *   Calls cluster_map_get with param_1 and param_2. If the result is non-zero, stores
 *   param_3 at address param_1[4] + param_2 * 4. The callee's role is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */
void cluster_map2_set_a(int *param_1,int param_2,uint32_t param_3)

{
  char cVar1;
  
  cVar1 = cluster_map_get((ClusterMap *)(uintptr_t)(param_1), param_2);
  if (cVar1 != '\0') {
    *(uint32_t *)(param_1[4] + param_2 * 4) = param_3;
  }
  return;
}

/* @k10d cluster_map2_set_b @ 0x1047e296
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_3 to a computed offset in the object if a check function returns non-zero.
 * summary:
 *   Calls cluster_map_get with the object pointer and an index. If the result is non-
 *   zero, it stores the third parameter at the address calculated as object[5] + index*4.
 *   This appears to be a guarded setter for an array member of a struct.
 * @end */
void cluster_map2_set_b(int *param_1,int param_2,uint32_t param_3)

{
  char cVar1;
  
  cVar1 = cluster_map_get((ClusterMap *)(uintptr_t)(param_1), param_2);
  if (cVar1 != '\0') {
    *(uint32_t *)(param_1[5] + param_2 * 4) = param_3;
  }
  return;
}

/* @k10d cluster_map2_get_a @ 0x1047e2bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a table at an index if a validity check passes, else 0.
 * summary:
 *   Calls cluster_map_get with the table base and index to get a boolean validity
 *   flag. If the flag is non-zero, it dereferences the pointer at param_1[4] plus the index
 *   offset to fetch a 32-bit word. If the flag is zero, it returns 0. The specific nature
 *   of the table and the validity check are unknown because the callee is not named.
 * @end */
uint32_t cluster_map2_get_a(int *param_1,int param_2)

{
  char cVar2;
  uint32_t uVar1;
  
  cVar2 = cluster_map_get((ClusterMap *)(uintptr_t)(param_1), param_2);
  if (cVar2 == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1[4] + param_2 * 4);
  }
  return uVar1;
}

/* @k10d cluster_map2_get_b @ 0x1047e2e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a table if a validity check passes, else returns 0.
 * summary:
 *   Calls cluster_map_get with the same two arguments to obtain a boolean-like
 *   status. If the status is non-zero, it dereferences the pointer at param_1[5] offset by
 *   param_2*4 and returns that 32-bit value. If the status is zero, it returns 0. The
 *   function acts as a guarded accessor for an array of 32-bit entries.
 * @end */
uint32_t cluster_map2_get_b(int *param_1,int param_2)

{
  char cVar2;
  uint32_t uVar1;
  
  cVar2 = cluster_map_get((ClusterMap *)(uintptr_t)(param_1), param_2);
  if (cVar2 == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1[5] + param_2 * 4);
  }
  return uVar1;
}

/* @k10d cluster_map2_fill_a @ 0x1047e308
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops from index 0 to param_1[1]-1, calling cluster_map2_set_a with the
 *   array, index, and param_2.
 * summary:
 *   Reads a count from param_1[1] and, if positive, iterates that many times invoking
 *   cluster_map2_set_a with the base pointer, the current index, and the second
 *   argument. No other side effects are visible in this function. The caller is
 *   process_event_and_update_state_103652c6.
 * @end */
void cluster_map2_fill_a(int *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < param_1[1]) {
    do {
      cluster_map2_set_a(param_1,iVar1,param_2);
      iVar1 = iVar1 + 1;
    } while (iVar1 < param_1[1]);
  }
  return;
}

/* @k10d cluster_map2_fill_b @ 0x1047e332
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops over param_1[1] elements, calling cluster_map2_set_b with the array,
 *   index, and param_2.
 * summary:
 *   Reads a count from param_1[1] and, if positive, iterates from 0 to count-1. Each
 *   iteration calls cluster_map2_set_b with the array pointer, the current
 *   index, and the second argument. The role of the array and the callee is not
 *   determinable from the provided information.
 * @end */
void cluster_map2_fill_b(int *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < param_1[1]) {
    do {
      cluster_map2_set_b(param_1,iVar1,param_2);
      iVar1 = iVar1 + 1;
    } while (iVar1 < param_1[1]);
  }
  return;
}
