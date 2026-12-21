#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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

cls_105b934c * aligned_pool_buf_new(cls_105b934c *self)

{
  if ((self != (cls_105b934c *)0x0) ||
     (self = (cls_105b934c *)heap_alloc((void *)0x18), self != (cls_105b934c *)0x0)) {
    self->field_0x14 = (uint32_t)&DAT_105b934c/*ROM*/;
    self->field_0x0 = 0;
    self->field_0x4 = 0;
    self->field_0x8 = 0;
    self->field_0xc = 0;
    self->field_0x10 = 0;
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

uint32_t * aligned_pool_buf_new_alloc(uint32_t *param_1,uint32_t param_2)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    param_1[5] = (uint32_t)&DAT_105b934c/*ROM*/;
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    aligned_pool_buf_alloc(param_1,param_2);
  }
  return param_1;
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

void aligned_pool_buf_delete(cls_105b934c *param_1,uint param_2)

{
  if (param_1 != (cls_105b934c *)0x0) {
    param_1->field_0x14 = (uint32_t)&DAT_105b934c/*ROM*/;
    aligned_pool_buf_release(param_1);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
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

uint aligned_pool_buf_alloc(int *param_1,int param_2)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  
  param_1[4] = 0;
  *param_1 = param_2 + 0xf;
  if (param_2 == 0) {
    param_1[4] = 1;
    uVar1 = 0;
  }
  else {
    uVar1 = 0;
    while( true ) {
      pvVar2 = (void *)get_system_heap();
      iVar3 = mempool_get_block(pvVar2,(void *)*param_1,0);
      param_1[1] = iVar3;
      if ((iVar3 != 0) || (uVar1 = uVar1 + 1, (uint)param_1[2] < uVar1)) break;
      check_kernel_call_success_10459fea(param_1[3]);
    }
    if (param_1[1] == 0) {
      *param_1 = 0;
      param_1[4] = 2;
      uVar1 = 0;
    }
    else {
      uVar1 = aligned_pool_buf_get_ptr((int)param_1);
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

uint aligned_pool_buf_get_ptr(int param_1)

{
  return *(int *)(param_1 + 4) + 0xfU & 0xfffffff0;
}

/* @k10d aligned_pool_buf_get_size @ 0x104bcd52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after aligned_pool_buf_get_ptr 0x104bcd44)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int aligned_pool_buf_get_size(int *param_1)

{
  return *param_1 + -0xf;
}

/* @k10d aligned_pool_buf_release @ 0x104bcd58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void aligned_pool_buf_release(cls_105b934c *param_1)

{
  void *pvVar1;
  
  if (param_1->field_0x4 != 0) {
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,(char*)(param_1) ->field_0x4);
  }
  param_1->field_0x0 = 0;
  param_1->field_0x4 = 0;
  return;
}
