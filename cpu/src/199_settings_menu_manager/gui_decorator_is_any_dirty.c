/* @k10d gui_decorator_is_any_dirty @ 0x10494892
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if either a virtual method result or a callee result is non-zero.
 * summary:
 *   Reads a pointer from param_1+0x48, then a sub-object at offset 0xc. Performs a virtual
 *   call on that sub-object (slot at offset 0x4c) with a this-adjustment. Calls
 *   gui_item_is_any_dirty with param_1. Returns the logical OR of the two results.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

bool gui_decorator_is_any_dirty(cls_105b4ad4 *raw_self)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int wrapped_obj;
  int vtbl_ptr;
  int wrapped_result;
  int item_result;

  if (self->wrapped != (GuiComponent *)0) {
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    vtbl_ptr = *(int *)(wrapped_obj + 0xc);
    {
      vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
      wrapped_result = (int)vt[9].fn(wrapped_obj + (int)vt[9].adj);
    }
  } else {
    wrapped_result = 0;
  }
  item_result = gui_item_is_any_dirty((cls_105b48dc *)raw_self);
  return (wrapped_result != 0) || (item_result != 0);
}
