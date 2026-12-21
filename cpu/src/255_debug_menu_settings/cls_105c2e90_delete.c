/* @k10d cls_105c2e90_delete @ 0x104ef8ce
 * name: verified (structural evidence: stores vtable 0x105c2e90 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c2e90 (vtable 0x105c2e90): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c2e90 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "fat_drive_desc.h"

void cls_105c2e90_delete(cls_105c2e90 *param_1,uint param_2)

{
  if (param_1 != (cls_105c2e90 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105c2e90/*ROM*/);
    param_1->field_0x4 = 0x105c2ec0/*ROM*/;
    fat_drive_desc_delete((FatDriveDesc *)(uintptr_t)(&param_1->field_0x34), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x28), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
