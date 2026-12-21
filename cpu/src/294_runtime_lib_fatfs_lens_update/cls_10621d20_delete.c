/* @k10d cls_10621d20_delete @ 0x105367e0
 * name: verified (structural evidence: stores vtable 0x10621d20 to *this; heap_free(this) under (param_2 & 1))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10621d20 (vtable 0x10621d20): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10621d20 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "svc_screen_base.h"

void cls_10621d20_delete(cls_10621d20 *param_1,uint param_2)

{
  if (param_1 != (cls_10621d20 *)0x0) {
    *(uint32_t *)&param_1->field_0x48 = (uint32_t)&DAT_10621d20;
    *(uint32_t *)&param_1->field_0x4c = (uint32_t)&DAT_10621d50;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x70), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
