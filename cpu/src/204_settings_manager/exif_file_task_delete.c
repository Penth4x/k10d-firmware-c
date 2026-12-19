/* @k10d exif_file_task_delete @ 0x1049a892
 * name: verified (structural evidence: stores vtable 0x105b573c to *this; heap_free(this) under (param_2 & 1))
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b573c (vtable 0x105b573c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b573c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void exif_file_task_delete(cls_105b573c *param_1,uint param_2)

{
  if (param_1 != (cls_105b573c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b573c/*ROM*/);
    param_1->field_0x4 = 0x105b5774/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105b578c/*ROM*/);
    free_heap_if_flagged_10482f3c(&param_1->field_0x40,2);
    cls_105a2b50_delete(&param_1->base_105a2b50,0);
    reset_vtable_and_free_if_flagged_10428182(&param_1->base_1059e478,0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
