/* @k10d cls_105b4130_delete @ 0x10491938
 * name: verified (structural evidence: stores vtable 0x105b4130 to *this; heap_free(this) under (param_2 & 1))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4130 (vtable 0x105b4130): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4130 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105b4130_delete(cls_105b4130 *param_1,uint param_2)

{
  if (param_1 != (cls_105b4130 *)0x0) {
    *(uint32_t *)&param_1->field_0x18 = (uint32_t)&DAT_105b4130/*ROM*/;
    cls_105b4104_delete((cls_105b4104 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
