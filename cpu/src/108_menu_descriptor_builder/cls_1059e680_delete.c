/* @k10d cls_1059e680_delete @ 0x1042a340
 * name: verified (structural evidence: stores vtable 0x1059e680 to *this; heap_free(this) under (param_2 & 1))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e680 (vtable 0x1059e680): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e680 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void cls_1059e680_delete(cls_1059e680 *param_1, uint param_2)

{
  if (param_1 != (cls_1059e680 *)0x0) {
    param_1->field_0x0 = 0x1059e680/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0xc)), 2);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
