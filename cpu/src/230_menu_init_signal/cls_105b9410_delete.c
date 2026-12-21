/* @k10d cls_105b9410_delete @ 0x104c3cc4
 * name: verified (structural evidence: stores vtable 0x105b9410 to *this; heap_free(this) under (param_2 & 1))
 * unit: 230_menu_init_signal (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9410 (vtable 0x105b9410): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9410 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "gui_size.h"
#include "playback_viewport.h"

void cls_105b9410_delete(cls_105b9410 *param_1, uint param_2)

{
  if (param_1 != (cls_105b9410 *)0x0) {
    param_1->field_0x0 = 0x105b9410/*ROM*/;
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(((char *)param_1 + 0x90)), 2);
    gui_size_delete((GuiSize *)(void *)(uintptr_t)(((char *)param_1 + 0x88)), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(((char *)param_1 + 0x78)), 2);
    playback_viewport_delete((PlaybackViewport *)(uintptr_t)(((char *)param_1 + 0x1c)),2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
