/* @k10d cls_1059ec78_delete @ 0x1042e18a
 * name: verified (structural evidence: stores vtable 0x1059ec78 to *this; heap_free(this) under (param_2 & 1))
 * unit: 109_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059ec78 (vtable 0x1059ec78): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059ec78 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "fat_geom_req.h"

void cls_1059ec78_delete(cls_1059ec78 *param_1, uint param_2)

{
  if (param_1 != (cls_1059ec78 *)0x0) {
    param_1->field_0x0 = 0x1059ec78/*ROM*/;
    param_1->field_0x8 = 0x1059ecb0/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x2c)), 2);
    fat_geom_req_delete((FatGeomReq *)(uintptr_t)(((char *)param_1 + 0x14)), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
