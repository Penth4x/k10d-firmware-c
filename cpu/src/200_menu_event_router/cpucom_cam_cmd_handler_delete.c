/* @k10d cpucom_cam_cmd_handler_delete @ 0x1049724a
 * name: verified (structural evidence: stores vtable 0x105b5524 to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5524 (vtable 0x105b5524): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5524 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_cam_cmd_handler_delete(cls_105b5524 *param_1, uint param_2)

{
  if (param_1 != (cls_105b5524 *)0x0) {
    param_1->field_0x0 = 0x105b5524/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
