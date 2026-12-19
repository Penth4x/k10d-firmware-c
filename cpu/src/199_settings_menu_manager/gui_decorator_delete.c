/* @k10d gui_decorator_delete @ 0x1049480e
 * name: verified (structural evidence: stores vtable 0x105b4ad4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4ad4 (vtable 0x105b4ad4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4ad4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_delete(cls_105b4ad4 *raw_self, uint flags)
{
  GuiDecoratorItem *self;
  int wrapped_obj;
  int vtbl_ptr;

  if (raw_self != (cls_105b4ad4 *)0x0) {
    self = (GuiDecoratorItem *)(void *)raw_self;
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_DECORATOR;
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    if (wrapped_obj != 0) {
      vtbl_ptr = *(int *)(wrapped_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[6].fn(wrapped_obj + (int)vt[6].adj, 3);
      }
    }
    gui_item_delete((cls_105b48dc *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
