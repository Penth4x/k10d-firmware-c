/* @k10d gui_numeric_delete @ 0x1049570e
 * name: verified (structural evidence: stores vtable 0x105b4ff0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4ff0 (vtable 0x105b4ff0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4ff0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_numeric_delete(cls_105b4ff0 *raw_self, uint flags)
{
  if (raw_self != (cls_105b4ff0 *)0x0) {
    ((GuiComponent *)(void *)raw_self)->vtable = (const vtbl_entry *)GUI_VTABLE_NUMERIC;
    gui_leaf_delete((cls_105b49ec *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
