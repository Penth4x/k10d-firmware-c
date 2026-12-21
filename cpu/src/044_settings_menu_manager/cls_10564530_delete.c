/* @k10d cls_10564530_delete @ 0x1039ff08
 * name: verified (structural evidence: stores vtable 0x10564530 to *this; heap_free(this) under (param_2 & 1))
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10564530 (vtable 0x10564530): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10564530 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "menu_state_iface.h"
#include "ui_screen_base.h"

void cls_10564530_delete(cls_10564530 *param_1,uint param_2)

{
  if (param_1 != (cls_10564530 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105643d0/*ROM*/);
    ui_screen_delete((UiScreenBase *)(uintptr_t)(cls_105b4254 *)&param_1->field5_0x8,2);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
