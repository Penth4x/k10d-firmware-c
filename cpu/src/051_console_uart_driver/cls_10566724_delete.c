/* @k10d cls_10566724_delete @ 0x103b4f00
 * name: verified (structural evidence: stores vtable 0x10566724 to *this; heap_free(this) under (param_2 & 1))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10566724 (vtable 0x10566724): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10566724 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "menu_state_iface.h"
#include "ui_screen_base.h"

void cls_10566724_delete(cls_10566724 *param_1,uint param_2)

{
  if (param_1 != (cls_10566724 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x10566724/*ROM*/);
    *(uint32_t *)&param_1->field_0x40 = 0x105667c4/*ROM*/;
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    param_1->field_0x0 = (uintptr_t)((void *)0x105643d0/*ROM*/);
    ui_screen_delete((UiScreenBase *)(uintptr_t)(cls_105b4254 *)&param_1->field5_0x8,2);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
