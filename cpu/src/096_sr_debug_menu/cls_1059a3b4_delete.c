/* @k10d cls_1059a3b4_delete @ 0x1040c7e4
 * name: verified (structural evidence: stores vtable 0x1059a3b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 096_sr_debug_menu (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059a3b4 (vtable 0x1059a3b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059a3b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_alarm.h"
#include "menu_state_iface.h"
#include "ui_screen_base.h"

void cls_1059a3b4_delete(cls_1059a3b4 *param_1, uint param_2)

{
  if (param_1 != (cls_1059a3b4 *)0x0) {
    param_1->field_0x0 = 0x1059a3b4/*ROM*/;
    param_1->field_0x44 = 0x1059a454/*ROM*/;
    heap_free_2((void *)param_1->field_0x178);
    param_1->field_0x178 = 0;
    heap_free_2((void *)param_1->field_0x224);
    param_1->field_0x224 = 0;
    heap_free_2((void *)param_1->field_0x2d0);
    param_1->field_0x2d0 = 0;
    heap_free_2((void *)param_1->field_0x37c);
    param_1->field_0x37c = 0;
    rtos_alarm_delete((RtosAlarm *)(param_1->_sub_0x40),0);
    param_1->field_0x0 = 0x105643d0/*ROM*/;
    ui_screen_delete((UiScreenBase *)(uintptr_t)(cls_105b4254 *)param_1->_sub_0x8,2);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
