/* @k10d cls_105b6a10_delete @ 0x104a8aca
 * name: verified (structural evidence: stores vtable 0x105b6a10 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6a10 (vtable 0x105b6a10): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6a10 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"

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
