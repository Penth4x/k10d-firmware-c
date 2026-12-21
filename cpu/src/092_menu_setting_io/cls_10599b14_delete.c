/* @k10d cls_10599b14_delete @ 0x1040a1ba
 * name: verified (structural evidence: stores vtable 0x10599b14 to *this; heap_free(this) under (param_2 & 1))
 * unit: 092_menu_setting_io (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10599b14 (vtable 0x10599b14): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10599b14 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "fat_dirent_pos.h"

void cls_10599b14_delete(cls_10599b14 *param_1,uint param_2)

{
  if (param_1 != (cls_10599b14 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x10599b14/*ROM*/);
    param_1->field_0x14 = 0x10599b34/*ROM*/;
    fat_dirent_pos_delete((FatDirentPos *)(uintptr_t)((char *)param_1 + 0x6e), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x60), 2);
    free_heap_if_flagged_104df482(&param_1->field_0x48,2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x18), 2);
    rtos_task_delete((RtosTask *)(&param_1->field_0x4),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
