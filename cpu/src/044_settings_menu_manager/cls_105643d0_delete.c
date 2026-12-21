/* @k10d cls_105643d0_delete @ 0x1039fc6e
 * name: verified (structural evidence: stores vtable 0x105643d0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105643d0 (vtable 0x105643d0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105643d0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "menu_state_iface.h"
#include "ui_screen_base.h"

void cls_105643d0_delete(cls_105643d0 *param_1,uint param_2)

{
  if (param_1 != (cls_105643d0 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105643d0/*ROM*/;
    ui_screen_delete((UiScreenBase *)(uintptr_t)(cls_105b4254 *)&param_1->field5_0x8,2);
    menu_state_iface_delete((MenuStateInterface *)&param_1->base_105b5224,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
