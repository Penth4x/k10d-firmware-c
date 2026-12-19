/* @k10d gui_container_delete @ 0x10493524
 * name: verified (structural evidence: stores vtable 0x105b44b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b44b4 (vtable 0x105b44b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b44b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_container_delete(cls_105b44b4 *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (cls_105b44b4 *)0x0) {
    param_1->field_0xc = (uintptr_t)(&DAT_105b44b4/*ROM*/);
    piVar1 = (int *)((uintptr_t)(param_1->field47_0x48));
    if ((uint32_t)(piVar1) != param_1->field_0x4c) {
      do {
        heap_free((void *)*piVar1);
        piVar1 = piVar1 + 1;
      } while ((uint32_t)(piVar1) != param_1->field_0x4c);
    }
    cls_105a5c2c_delete((cls_105a5c2c *)&param_1->field47_0x48,2);
    cls_105b48dc_delete((cls_105b48dc *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
