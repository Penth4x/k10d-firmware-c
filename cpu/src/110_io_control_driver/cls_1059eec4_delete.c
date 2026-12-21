/* @k10d cls_1059eec4_delete @ 0x1042e7d2
 * name: verified (structural evidence: stores vtable 0x1059eec4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059eec4 (vtable 0x1059eec4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059eec4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"

#include "rtos_event_flag.h"
void cls_1059eec4_delete(cls_1059eec4 *param_1, uint param_2)

{
  if (param_1 != (cls_1059eec4 *)0x0) {
    param_1->field_0x0 = 0x1059eec4/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x74)), 2);
    camera_model_info_delete(((char *)param_1 + 0x48),2);
    free_heap_if_flagged_1042f144(((char *)param_1 + 0x8),2);
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
