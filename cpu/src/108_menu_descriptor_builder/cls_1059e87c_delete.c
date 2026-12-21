/* @k10d cls_1059e87c_delete @ 0x1042ba48
 * name: verified (structural evidence: stores vtable 0x1059e87c to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e87c (vtable 0x1059e87c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e87c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_1059e87c_delete(cls_1059e87c *param_1, uint param_2)

{
  if (param_1 != (cls_1059e87c *)0x0) {
    param_1->field_0x0 = 0x1059e87c/*ROM*/;
    client_handler_base_delete((ClientHandlerBase *)(void *)(&param_1->base_1059e4b0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
