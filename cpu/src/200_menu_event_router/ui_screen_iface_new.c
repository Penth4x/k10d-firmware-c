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
