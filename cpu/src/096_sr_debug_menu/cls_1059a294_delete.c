/* @k10d cls_1059a294_delete @ 0x1040c47a
 * name: verified (structural evidence: stores vtable 0x1059a294 to *this; heap_free(this) under (param_2 & 1))
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059a294 (vtable 0x1059a294): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059a294 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"

void cls_1059a294_delete(cls_1059a294 *param_1,uint param_2)

{
  void *pvVar1;
  
  if (param_1 != (cls_1059a294 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1059a294/*ROM*/);
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,(char*)(param_1) ->field_0x4);
    pvVar1 = (void *)get_system_heap();
    mempool_release_block(pvVar1,(char*)(param_1) ->field_0x8);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x14), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
