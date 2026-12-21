/* @k10d cls_105aa40c_delete @ 0x10475154
 * name: verified (structural evidence: stores vtable 0x105aa40c to *this; heap_free(this) under (param_2 & 1))
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa40c (vtable 0x105aa40c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa40c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_105aa40c_delete(cls_105aa40c *param_1, uint param_2)

{
  if (param_1 != (cls_105aa40c *)0x0) {
    param_1->field_0x0 = 0x105aa40c/*ROM*/;
    free_heap_if_flag_set_1047740c(((char *)param_1 + 0x2c),2);
    delete_object_if_owned(((char *)param_1 + 0xc),2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
