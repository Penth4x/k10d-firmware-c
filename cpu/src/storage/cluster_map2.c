/* ---------------------------------------------------------------------------
 * cluster_map2.c — ClusterMap2 (vtable 0x105aae94, 0x18 bytes: ClusterMap + two u32 side arrays), 11 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"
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
ClusterMap2 *cluster_map2_new(ClusterMap2 *self)

{
  if ((self != NULL) ||
     (self = (ClusterMap2 *)heap_alloc((void *)sizeof(ClusterMap2)), self != NULL)) {
    cluster_map_new(&self->base);
    self->base.vtable = (uint32_t)&DAT_105aae94/*ROM*/;
    self->arr_a = NULL;
    self->arr_b = NULL;
  }
  return self;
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
void cluster_map2_delete(ClusterMap2 *self, uint flags)

{
  if (self != NULL) {
    self->base.vtable = (uint32_t)&DAT_105aae94/*ROM*/;
    cluster_map_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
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
uint32_t cluster_map2_alloc(ClusterMap2 *self,int pool_flags,int count)

{
  int iVar1;
  void *pvVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  
  uVar4 = 0;
  iVar1 = cluster_map_alloc(&self->base, pool_flags, (void *)count);
  if (iVar1 != 0) {
    pvVar2 = (void *)get_system_heap();
    uVar3 = mempool_get_block(pvVar2,(void *)(count << 2),pool_flags);
    self->arr_a = (uint32_t *)(uintptr_t)uVar3;
    pvVar2 = (void *)get_system_heap();
    iVar1 = mempool_get_block(pvVar2,(void *)(count << 2),pool_flags);
    self->arr_b = (uint32_t *)(uintptr_t)iVar1;
    if ((self->arr_a == NULL) || (iVar1 == 0)) {
      (((vtbl_entry*)(self->base.vtable))[3].fn)
                ((int)(uintptr_t)self + (int)((vtbl_entry*)(self->base.vtable))[3].adj);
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
uint32_t cluster_map2_release(ClusterMap2 *self)

{
  void *pvVar1;
  
  cluster_map_release(&self->base);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,self->arr_a);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,self->arr_b);
  return 1;
}

/* @k10d cluster_map2_clear @ 0x1047e22a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
bool cluster_map2_clear(ClusterMap2 *self)

{
  bool bVar1;
  
  bVar1 = cluster_map_clear(&self->base);
  if (bVar1) {
    fill_byte_array(self->arr_a,0,self->base.count << 2);
    fill_byte_array(self->arr_b,0,self->base.count << 2);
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
void cluster_map2_set_a(ClusterMap2 *self,int param_2,uint32_t param_3)

{
  char cVar1;
  
  cVar1 = cluster_map_get(&self->base, param_2);
  if (cVar1 != '\0') {
    self->arr_a[param_2] = param_3;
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
void cluster_map2_set_b(ClusterMap2 *self,int param_2,uint32_t param_3)

{
  char cVar1;
  
  cVar1 = cluster_map_get(&self->base, param_2);
  if (cVar1 != '\0') {
    self->arr_b[param_2] = param_3;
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
uint32_t cluster_map2_get_a(ClusterMap2 *self,int param_2)

{
  char cVar2;
  uint32_t uVar1;
  
  cVar2 = cluster_map_get(&self->base, param_2);
  if (cVar2 == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = self->arr_a[param_2];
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
uint32_t cluster_map2_get_b(ClusterMap2 *self,int param_2)

{
  char cVar2;
  uint32_t uVar1;
  
  cVar2 = cluster_map_get(&self->base, param_2);
  if (cVar2 == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = self->arr_b[param_2];
  }
  return uVar1;
}

/* @k10d cluster_map2_fill_a @ 0x1047e308
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops from index 0 to self->base.count-1, calling cluster_map2_set_a with the
 *   array, index, and param_2.
 * summary:
 *   Reads a count from self->base.count and, if positive, iterates that many times invoking
 *   cluster_map2_set_a with the base pointer, the current index, and the second
 *   argument. No other side effects are visible in this function. The caller is
 *   process_event_and_update_state_103652c6.
 * @end */
void cluster_map2_fill_a(ClusterMap2 *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < self->base.count) {
    do {
      cluster_map2_set_a(self,iVar1,param_2);
      iVar1 = iVar1 + 1;
    } while (iVar1 < self->base.count);
  }
  return;
}

/* @k10d cluster_map2_fill_b @ 0x1047e332
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Loops over self->base.count elements, calling cluster_map2_set_b with the array,
 *   index, and param_2.
 * summary:
 *   Reads a count from self->base.count and, if positive, iterates from 0 to count-1. Each
 *   iteration calls cluster_map2_set_b with the array pointer, the current
 *   index, and the second argument. The role of the array and the callee is not
 *   determinable from the provided information.
 * @end */
void cluster_map2_fill_b(ClusterMap2 *self,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < self->base.count) {
    do {
      cluster_map2_set_b(self,iVar1,param_2);
      iVar1 = iVar1 + 1;
    } while (iVar1 < self->base.count);
  }
  return;
}
