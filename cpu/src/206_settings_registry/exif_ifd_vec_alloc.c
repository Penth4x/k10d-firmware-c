#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"
#include "exif_ifd_vec_alloc.h"

/* @k10d cls_105b6a10_new @ 0x104a8a96
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b6a10; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6a10 (vtable 0x105b6a10, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b6a10; returns param_1
 * @end */
cls_105a5c3c * exif_ifd_vec_alloc_new(cls_105b6a10 *param_1)

{
  if ((param_1 != (cls_105b6a10 *)0x0) ||
     (param_1 = (cls_105b6a10 *)heap_alloc((void *)4), param_1 != (cls_105b6a10 *)0x0)) {
    ptr_vec_alloc_new((PtrVecAllocator *)param_1);
    ((cls_105a5c3c *)param_1)->field_0x0 = (uintptr_t)((void *)0x105b6a10/*ROM*/);
  }
  return (cls_105a5c3c *)param_1;
}

/* @k10d cls_105b6a10_delete @ 0x104a8aca
 * name: verified (structural evidence: stores vtable 0x105b6a10 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6a10 (vtable 0x105b6a10): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6a10 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_ifd_vec_alloc_delete(cls_105b6a10 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6a10 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b6a10/*ROM*/);
    ptr_vec_alloc_delete((PtrVecAllocator *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d allocate_heap_block_by_index @ 0x104a8b00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_vec_alloc_alloc(uint32_t param_1,int param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_get_block(pvVar1,(void *)(param_2 << 2),2);
  return;
}

/* @k10d release_heap_block_104a8b22 @ 0x104a8b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_ifd_vec_alloc_free(uint32_t param_1,void *param_2)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,param_2);
  return;
}

/* @k10d clamp_value_to_max_104a8b40 @ 0x104a8b40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint exif_ifd_vec_alloc_min(uint param_1,uint param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d return_max_of_two_104a8b48 @ 0x104a8b48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the larger of two unsigned integer arguments.
 * summary:
 *   The function compares param_1 and param_2. If param_1 is less than or equal to param_2,
 *   it sets param_1 to param_2. It returns param_1, effectively returning the maximum of
 *   the two inputs. No memory accesses or side effects are observed.
 * @end */
uint exif_ifd_vec_alloc_max(uint param_1,uint param_2)

{
  if (param_1 <= param_2) {
    param_1 = param_2;
  }
  return param_1;
}
