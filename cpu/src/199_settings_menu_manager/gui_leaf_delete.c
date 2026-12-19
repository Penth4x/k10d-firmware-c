/* @k10d gui_leaf_delete @ 0x10494720
 * name: verified (structural evidence: stores vtable 0x105b49ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b49ec (vtable 0x105b49ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b49ec to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_leaf_delete(cls_105b49ec *raw_self, uint flags)
{
  GuiComponent *self;

  if (raw_self != (cls_105b49ec *)0x0) {
    self = (GuiComponent *)(void *)raw_self;
    self->vtable = (const vtbl_entry *)GUI_VTABLE_LEAF;
    gui_component_delete((cls_105b45e4 *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
