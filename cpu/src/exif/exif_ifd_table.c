#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_param_mgr.h"
#include "rtos_heap_pool.h"
#include "exif_tag_entry.h"
#include "ptr_vec.h"
#include "exif_ifd_vec_alloc.h"
#include "exif_ifd_table.h"

/* @k10d cls_105b6a00_new @ 0x104a8692
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105b6a00 object, heap-allocating it if param_1 is NULL, and
 *   initializes its base and member fields.
 * summary:
 *   Allocates 0x38 bytes via allocate_heap_pool_block_104a89ae when param_1 is NULL, sets
 *   the vtable pointer to 0x105b6a00, and calls the base class constructor
 *   cls_105b6a10_new. It initializes a member at offset 0x04 via ptr_vec_new_with_capacity using
 *   param_2 and a value from get_or_create_singleton_1051b824, and sets several other
 *   fields to zero or 0xffffffff. Returns the object pointer in r4.
 * @end */
ExifIfdTable * exif_ifd_table_new(ExifIfdTable *self,uint32_t param_2)

{
  uint32_t uVar1;
  
  if ((self != (ExifIfdTable *)0x0) ||
     (self = (ExifIfdTable *)exif_ifd_table_pool_alloc((void *)0x38), self != (ExifIfdTable *)0x0)) {
    self->vtable = 0x105b6a00/*ROM*/;
    exif_ifd_vec_alloc_new(&self->alloc);
    uVar1 = get_or_create_singleton_1051b824();
    ptr_vec_new_with_capacity(&self->entries, param_2, (PtrVecAllocator *)uVar1);
    self->iter = (void **)0x0;
    initialize_lens_update_object((cls_105b6a10 *)&self->ifd_type,8);
    self->base_offset = 0;
    self->next_ifd = (ExifIfdTable *)0x0;
    self->field_30 = 0;
    self->ifd_type = 0xffffffff;
    self->ifd_index = 0;
  }
  return self;
}

/* @k10d destroy_cls_105b6a00_members @ 0x104a8704
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Destroys the members of a cls_105b6a00 object and invokes its base class destructor.
 * summary:
 *   This function is the body of the virtual destructor (slot 1) for class cls_105b6a00. It
 *   first nulls out a pointer at offset 0x34 (param_1[0xd]), then calls
 *   ptr_vec_clear and ptr_vec_delete on the member at offset 4. It then
 *   calls the base class destructor cls_105b6a10_delete. If the second argument (param_2)
 *   has bit 0 set, it calls release_heap_block_104a89ce, likely for additional cleanup or
 *   deallocation.
 * @end */
void exif_ifd_table_delete(ExifIfdTable *self,uint param_2)

{
  if (self != (ExifIfdTable *)0x0) {
    self->vtable = 0x105b6a00/*ROM*/;
    ptr_vec_clear(&self->entries);
    ptr_vec_delete(&self->entries,2);
    exif_ifd_vec_alloc_delete(&self->alloc,2);
    if ((param_2 & 1) != 0) {
      exif_ifd_table_pool_free((void *)self);
    }
  }
  return;
}

/* @k10d forward_two_params_to_helper_104a874a @ 0x104a874a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_table_add_entry(ExifIfdTable *self,uint32_t param_2)

{
  uint32_t uStack_c;
  
  uStack_c = param_2;
  ptr_vec_push_back(&self->entries,&uStack_c);
  return;
}

/* @k10d peek_queue_head @ 0x104a8764
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the value at the head of a circular buffer without removing it.
 * summary:
 *   Reads the head pointer from offset 0x1c of the structure pointed to by param_1. If the
 *   head pointer equals the tail pointer at offset 8, the buffer is empty and 0 is
 *   returned. Otherwise, the value stored at the head pointer is returned. No pointers are
 *   advanced, so this is a non-destructive peek operation.
 * @end */
uint32_t exif_ifd_table_first(ExifIfdTable *self)

{
  void **puVar1;
  uint32_t uVar2;
  
  puVar1 = self->entries.begin;
  self->iter = puVar1;
  if (puVar1 == self->entries.end) {
    uVar2 = 0;
  }
  else {
    uVar2 = (uint32_t)(uintptr_t)*puVar1;
  }
  return uVar2;
}

/* @k10d pop_queue_head @ 0x104a877e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Removes and returns the first element from a linked list or queue structure.
 * summary:
 *   The function treats param_1 as a pointer to a structure containing two pointers at
 *   offsets 0x1c and 0x8. It compares these pointers; if they differ, it advances the
 *   pointer at 0x1c by 4 bytes (one word) and returns the value at the new location. If the
 *   pointers become equal after the advance, it returns 0. This is a standard dequeue
 *   operation for a singly-linked list or circular buffer where 0x1c is the head/tail
 *   pointer and 0x8 is the other boundary.
 * @end */
uint32_t exif_ifd_table_next(ExifIfdTable *self)

{
  uint32_t uVar1;
  void **puVar2;
  
  uVar1 = 0;
  if (self->iter != self->entries.end) {
    puVar2 = self->iter + 1;
    self->iter = puVar2;
    if (puVar2 == self->entries.end) {
      uVar1 = 0;
    }
    else {
      uVar1 = (uint32_t)(uintptr_t)*puVar2;
    }
  }
  return uVar1;
}

/* @k10d find_entry_by_ushort_key @ 0x104a87a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
ushort * exif_ifd_table_find_tag(ExifIfdTable *self,uint param_2)

{
  void **puVar1;
  
  puVar1 = self->entries.begin;
  if (puVar1 != self->entries.end) {
    do {
      if (param_2 == *(ushort *)*puVar1) {
        return (ushort *)*puVar1;
      }
      puVar1 = puVar1 + 1;
    } while (puVar1 != self->entries.end);
  }
  return (ushort *)0x0;
}

/* @k10d find_entry_by_id_in_table @ 0x104a87d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
int exif_ifd_table_get_tag_entry_offset(ExifIfdTable *self,uint param_2)

{
  void **puVar1;
  int iVar2;
  
  puVar1 = self->entries.begin;
  iVar2 = (int)self->base_offset + 2;
  if (puVar1 != self->entries.end) {
    do {
      if (param_2 == *(ushort *)*puVar1) {
        return iVar2;
      }
      puVar1 = puVar1 + 1;
      iVar2 = iVar2 + 0xc;
    } while (puVar1 != self->entries.end);
  }
  return iVar2;
}

/* @k10d iterate_and_invoke_virtual_method @ 0x104a87fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_table_destroy_entries(ExifIfdTable *self)

{
  int iVar1;
  void **piVar2;
  
  piVar2 = self->entries.begin;
  if (piVar2 != self->entries.end) {
    do {
      iVar1 = (int)(uintptr_t)*piVar2;
      if (iVar1 != 0) {
        (((vtbl_entry*)(*(int *)(iVar1 + 0x10)))[1].fn)
                  (*(short *)(*(int *)(iVar1 + 0x10) + 8) + iVar1,3);
      }
      piVar2 = piVar2 + 1;
    } while (piVar2 != self->entries.end);
  }
  return;
}

/* @k10d sum_two_values_plus_six @ 0x104a8836
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the sum of two helper results plus a constant 6.
 * summary:
 *   Calls compute_scaled_interval and sum_range_via_two_helpers with the same parameter and
 *   adds their return values together with the constant 6. No side effects are visible in
 *   this function itself. The role of the two callees is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */
int exif_ifd_table_get_total_size(ExifIfdTable *self)

{
  int iVar1;
  int iVar2;
  
  iVar1 = exif_ifd_table_get_dir_bytes(self);
  iVar2 = exif_ifd_table_get_ext_data_bytes(self);
  return iVar1 + 6 + iVar2;
}

/* @k10d dispatch_event_to_subscribers @ 0x104a8850
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates a list of subscriber objects and invokes their virtual handlers with a
 *   computed event payload.
 * summary:
 *   The function calculates a size or offset from fields in param_1 and invokes a virtual
 *   method on param_2 (slot at offset 0x1c) to initialize or notify. It then loops through
 *   an array of pointers (from param_1+4 to param_1+8), calling virtual methods on each
 *   element (and optionally on param_3) with an incrementing offset. Finally, it calls
 *   another virtual method on param_2 (slot at 0x24) with a value derived from param_1+0x2c
 *   and checks the result of a virtual call on param_2 (slot at 0x4c) to return a boolean
 *   status. The structure strongly resembles a C++ event dispatch or observer pattern
 *   implementation.
 * @end */
bool exif_ifd_table_write(ExifIfdTable *self,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  void **piVar3;
  int iVar4;
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_10;
    uint8_t pad_0_[2];
    uint16_t uStack_a;
  } frame_;
  iVar1 = (int)(uintptr_t)self->entries.end - (int)(uintptr_t)self->entries.begin;
  frame_.uStack_a = (uint16_t)((int)(((uint)(iVar1 >> 1) >> 0x1e) + iVar1) >> 2);
  (((vtbl_entry*)(*param_2))[3].fn)
            ((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,&frame_.uStack_a,1,
             self->base_offset);
  iVar4 = (int)self->base_offset + 2;
  iVar1 = exif_ifd_table_get_dir_bytes(self);
  iVar1 = iVar1 + iVar4;
  piVar3 = self->entries.begin;
  if (piVar3 != self->entries.end) {
    do {
      iVar2 = (int)(uintptr_t)*piVar3;
      if (param_3 != 0) {
        (((vtbl_entry*)(*(int *)(param_3 + 4)))[5].fn)
                  (((vtbl_entry*)(*(int *)(param_3 + 4)))[5].adj + param_3,iVar2,
                   self->ifd_type,self->ifd_index);
      }
      (((vtbl_entry*)(*(int *)(iVar2 + 0x10)))[3].fn)
                (((vtbl_entry*)(*(int *)(iVar2 + 0x10)))[3].adj + iVar2,param_2,iVar4);
      piVar3 = piVar3 + 1;
      iVar4 = iVar4 + 0xc;
    } while (piVar3 != self->entries.end);
  }
  if (self->next_ifd == (ExifIfdTable *)0x0) {
    frame_.uStack_10 = 0;
  }
  else {
    frame_.uStack_10 = self->next_ifd->base_offset;
  }
  (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,&frame_.uStack_10,1,iVar1)
  ;
  iVar1 = (((vtbl_entry*)(*param_2))[9].fn)((int)((vtbl_entry*)(*param_2))[9].adj + (int)param_2);
  return iVar1 == 0;
}

/* @k10d layout_list_items_sequentially @ 0x104a8958
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of items, computing each item's size and writing a running
 *   offset into each item.
 * summary:
 *   Reads a base offset from param_1+0x28 and a value from compute_scaled_interval to form
 *   an initial cursor. It walks a pointer array between param_1+4 and param_1+8, calling
 *   compute_weighted_value and align_size_to_four_bytes to obtain a size for each element,
 *   then stores the current cursor into element+8 and advances the cursor by that size.
 *   This is a classic sequential layout/packing pass over a list of objects.
 * @end */
void exif_ifd_table_layout_offsets(ExifIfdTable *self)

{
  int iVar1;
  int iVar2;
  void **piVar3;
  int iVar4;
  
  iVar2 = (int)self->base_offset;
  iVar1 = exif_ifd_table_get_dir_bytes(self);
  iVar1 = iVar1 + iVar2 + 6;
  piVar3 = self->entries.begin;
  if (piVar3 != self->entries.end) {
    do {
      iVar4 = (int)(uintptr_t)*piVar3;
      iVar2 = exif_tag_entry_get_byte_size((ExifTagEntry *)(uintptr_t)(iVar4));
      iVar2 = exif_ifd_table_ext_data_size(self,iVar2);
      if (iVar2 != 0) {
        *(int *)(iVar4 + 8) = iVar1;
        iVar1 = iVar1 + iVar2;
      }
      piVar3 = piVar3 + 1;
    } while (piVar3 != self->entries.end);
  }
  return;
}

/* @k10d allocate_heap_pool_block_104a89ae @ 0x104a89ae
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a block from pool 2 of the system heap using the given size parameter.
 * summary:
 *   Retrieves the system heap descriptor via get_system_heap and passes it to
 *   mempool_get_block with pool index 2 and the input size. Returns the allocated block
 *   pointer or null. The caller is a class constructor/destructor body, suggesting this is
 *   a helper for object memory management.
 * @end */
uint32_t exif_ifd_table_pool_alloc(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,param_1,2);
  return uVar2;
}

/* @k10d release_heap_block_104a89ce @ 0x104a89ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_table_pool_free(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_1);
  return;
}

/* @k10d allocate_pool_two_block @ 0x104a89ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a block from pool 2 of the system heap and returns it.
 * summary:
 *   Fetches the system heap descriptor via get_system_heap and calls mempool_get_block with
 *   pool index 2 and the caller-provided param_1. The allocated block pointer is returned
 *   in r4 despite the void return type. No other side effects are visible.
 * @end */
void exif_ifd_table_pool_alloc_v(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,param_1,2);
  return;
}

/* @k10d release_heap_block_104a8a0c @ 0x104a8a0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_table_pool_free_v(void *param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_1);
  return;
}

/* @k10d compute_scaled_interval @ 0x104a8a2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
int exif_ifd_table_get_dir_bytes(ExifIfdTable *self)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)self->entries.end - (int)(uintptr_t)self->entries.begin;
  return ((int)(((uint)(iVar1 >> 1) >> 0x1e) + iVar1) >> 2) * 0xc;
}

/* @k10d sum_range_via_two_helpers @ 0x104a8a46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates over a pointer range in a struct, calling two helpers per element and
 *   accumulating their results.
 * summary:
 *   Reads a start pointer from param_1+4 and an end pointer from param_1+8. Loops while
 *   start != end, calling compute_weighted_value on the current element and then
 *   align_size_to_four_bytes with the struct and the first result, adding the second result
 *   to a running total. Returns the accumulated sum.
 * @end */
int exif_ifd_table_get_ext_data_bytes(ExifIfdTable *self)

{
  int iVar1;
  void **piVar2;
  int iVar3;
  
  piVar2 = self->entries.begin;
  iVar3 = 0;
  if (piVar2 != self->entries.end) {
    do {
      iVar1 = exif_tag_entry_get_byte_size((ExifTagEntry *)(uintptr_t)((int)(uintptr_t)*piVar2));
      iVar1 = exif_ifd_table_ext_data_size(self,iVar1);
      iVar3 = iVar1 + iVar3;
      piVar2 = piVar2 + 1;
    } while (piVar2 != self->entries.end);
  }
  return iVar3;
}

/* @k10d align_size_to_four_bytes @ 0x104a8a82
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns param_2 rounded up to the next multiple of 4 if it is at least 5, otherwise 0.
 * summary:
 *   The function checks if param_2 is less than 5; if so it returns 0. Otherwise it adds 3
 *   to param_2 and masks with 0xfffffffc to round up to the nearest 4-byte boundary. It
 *   does not call any other functions and has no side effects.
 * @end */
uint exif_ifd_table_ext_data_size(ExifIfdTable *self,uint param_2)

{
  uint uVar1;
  
  if (param_2 < 5) {
    uVar1 = 0;
  }
  else {
    uVar1 = param_2 + 3 & 0xfffffffc;
  }
  return uVar1;
}
