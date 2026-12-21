/* @k10d cls_105b9574_delete @ 0x104c438a
 * name: verified (structural evidence: stores vtable 0x105b9574 to *this; heap_free(this) under (param_2 & 1))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9574 (vtable 0x105b9574): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9574 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "gui_size.h"
#include "rtos_task.h"
#include "async_listener_slot.h"

void cls_105b9574_delete(cls_105b9574 *param_1,uint param_2)

{
  if (param_1 != (cls_105b9574 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b9574/*ROM*/);
    param_1->field_0x14 = 0x105b95ac/*ROM*/;
    param_1->field_0x18 = 0x105b95c4/*ROM*/;
    gui_size_delete((GuiSize *)(void *)&param_1->field_0x1e8, 2);
    gui_size_delete((GuiSize *)(void *)&param_1->field_0xc4, 2);
    gui_size_delete((GuiSize *)(void *)&param_1->field_0x54, 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x34), 2);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    rtos_task_delete((RtosTask *)(&param_1->field_0x4),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
