#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"
#include "aligned_pool_buf.h"

/* @k10d aligned_pool_buf_new @ 0x104bcc1c
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b934c; returns param_1)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b934c (vtable 0x105b934c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b934c; returns param_1
 * @end */

AlignedPoolBuf * aligned_pool_buf_new(AlignedPoolBuf *self)
{
  if ((self != (AlignedPoolBuf *)0x0) ||
     (self = (AlignedPoolBuf *)heap_alloc((void *)sizeof(AlignedPoolBuf)), self != (AlignedPoolBuf *)0x0)) {
    self->vtable = (uint32_t)&DAT_105b934c/*ROM*/;
    self->alloc_size = 0;
    self->raw_ptr = 0;
    self->max_retries = 0;
    self->retry_delay = 0;
    self->status = 0;
  }
  return self;
}

/* @k10d aligned_pool_buf_new_alloc @ 0x104bcc54
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b934c; returns param_1)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b934c (vtable 0x105b934c, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b934c; returns param_1
 * @end */

AlignedPoolBuf * aligned_pool_buf_new_alloc(AlignedPoolBuf *self, uint32_t size)
{
  if ((self != (AlignedPoolBuf *)0x0) ||
     (self = (AlignedPoolBuf *)heap_alloc((void *)sizeof(AlignedPoolBuf)), self != (AlignedPoolBuf *)0x0)) {
    self->vtable = (uint32_t)&DAT_105b934c/*ROM*/;
    self->alloc_size = 0;
    self->raw_ptr = 0;
    self->max_retries = 0;
    self->retry_delay = 0;
    self->status = 0;
    aligned_pool_buf_alloc(self,(int)size);
  }
  return self;
}

/* @k10d aligned_pool_buf_delete @ 0x104bcc9e
 * name: verified (structural evidence: stores vtable 0x105b934c to *this; heap_free(this) under (param_2 & 1))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b934c (vtable 0x105b934c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b934c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void aligned_pool_buf_delete(AlignedPoolBuf *self, uint flags)
{
  if (self != (AlignedPoolBuf *)0x0) {
    self->vtable = (uint32_t)&DAT_105b934c/*ROM*/;
    aligned_pool_buf_release(self);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d aligned_pool_buf_alloc @ 0x104bccce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a buffer descriptor struct by allocating a memory block from the system
 *   heap pool.
 * summary:
 *   Sets the struct's size field to param_2 + 0xf and initializes a status flag. If param_2
 *   is non-zero, it attempts to allocate a memory block of that size from the system heap
 *   using mempool_get_block, retrying up to the limit specified in param_1[2]. On success,
 *   it stores the pointer in param_1[1] and calls aligned_pool_buf_get_ptr; on failure, it
 *   sets the status to 2. If param_2 is zero, it sets the status to 1.
 * @end */

uint aligned_pool_buf_alloc(AlignedPoolBuf *self, int size)
{
  uint uVar1;
  void *pvVar2;
  int iVar3;

  self->status = 0;
  self->alloc_size = (uint32_t)(size + 0xf);
  if (size == 0) {
    self->status = 1;
    uVar1 = 0;
  }
  else {
    uVar1 = 0;
    while( true ) {
      pvVar2 = (void *)get_system_heap();
      iVar3 = mempool_get_block(pvVar2,(void *)self->alloc_size,0);
      self->raw_ptr = (uintptr_t)iVar3;
      if ((iVar3 != 0) || (uVar1 = uVar1 + 1, self->max_retries < uVar1)) break;
      check_kernel_call_success_10459fea(self->retry_delay);
    }
    if (self->raw_ptr == 0) {
      self->alloc_size = 0;
      self->status = 2;
      uVar1 = 0;
    }
    else {
      uVar1 = aligned_pool_buf_get_ptr(self);
    }
  }
  return uVar1;
}

/* @k10d aligned_pool_buf_get_ptr @ 0x104bcd44
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the value at offset 4 of the input pointer, aligned down to a 16-byte boundary.
 * summary:
 *   The function reads an integer from the memory location at param_1 + 4. It adds 0xf to
 *   this value and then masks the result with 0xfffffff0. This operation effectively rounds
 *   the retrieved value up to the next multiple of 16 (or aligns it to a 16-byte boundary).
 *   There are no callees or side effects.
 * @end */

uint aligned_pool_buf_get_ptr(AlignedPoolBuf *self)
{
  return (uint)self->raw_ptr + 0xfU & 0xfffffff0;
}

/* @k10d aligned_pool_buf_get_size @ 0x104bcd52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after aligned_pool_buf_get_ptr 0x104bcd44)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

int aligned_pool_buf_get_size(AlignedPoolBuf *self)
{
  return (int)self->alloc_size + -0xf;
}

/* @k10d aligned_pool_buf_release @ 0x104bcd58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void aligned_pool_buf_release(AlignedPoolBuf *self)
{
  void *pvVar1;

  if (self->raw_ptr != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,(char *)self->raw_ptr);
  }
  self->alloc_size = 0;
  self->raw_ptr = 0;
  return;
}
