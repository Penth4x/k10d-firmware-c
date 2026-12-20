/* @k10d ui_screen_iface_delete @ 0x1049689c
 * name: verified (structural evidence: stores vtable 0x105b51ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b51ec (vtable 0x105b51ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b51ec to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ui_screen_iface_delete(cls_105b51ec *param_1,uint param_2)

{
  if (param_1 != (cls_105b51ec *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105b51ec/*ROM*/);
    reset_vtable_and_free_if_owned_104281c2(&param_1->base_1059e490,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
