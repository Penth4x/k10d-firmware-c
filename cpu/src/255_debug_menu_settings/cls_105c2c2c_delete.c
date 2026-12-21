/* @k10d cls_105c2c2c_delete @ 0x104ed4a6
 * name: verified (structural evidence: stores vtable 0x105c2c2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2c2c (vtable 0x105c2c2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2c2c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_105c2c2c_delete(cls_105c2c2c *param_1,uint param_2)

{
  if (param_1 != (cls_105c2c2c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2c2c/*ROM*/);
    param_1->field_0x4 = 0x105c2c5c/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
