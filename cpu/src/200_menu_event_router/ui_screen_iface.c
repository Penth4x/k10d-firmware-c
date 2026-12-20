/* @k10d ui_screen_iface_new @ 0x10496868
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b51ec; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b51ec (vtable 0x105b51ec, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b51ec; returns param_1
 * @end */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
cls_1059e490 * ui_screen_iface_new(cls_105b51ec *obj)
{
  if (obj == NULL) {
    obj = (cls_105b51ec *)heap_alloc((void *)4);
    if (obj == NULL)
      return NULL;
  }
  cls_1059e490_new((cls_1059e490 *)obj);
  ((cls_1059e490 *)obj)->field_0x0 = (uint32_t)&DAT_105b51ec;
  return (cls_1059e490 *)obj;
}

/* @k10d ui_screen_iface_delete @ 0x1049689c
 * name: verified (structural evidence: stores vtable 0x105b51ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b51ec (vtable 0x105b51ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b51ec to *this; heap_free(this) under (param_2 & 1)
 * @end */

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
