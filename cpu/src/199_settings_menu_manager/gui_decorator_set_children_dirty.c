/* @k10d gui_decorator_set_children_dirty @ 0x104948f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object reached via a double pointer dereference from
 *   param_1.
 * summary:
 *   The function first calls gui_item_set_sub_items_dirty, then dereferences the
 *   pointer at param_1+0x48 and reads an offset at +0xc to get a vtable-like pointer. It
 *   performs a virtual call using the standard Cfront idiom, passing the adjusted object
 *   pointer and param_2 as arguments. The specific subsystem or role of the object is not
 *   determinable from the provided pseudocode and single unnamed callee.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_set_children_dirty(cls_105b4ad4 *raw_self, uint32_t flags)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int wrapped_obj;
  int vtbl_ptr;

  gui_item_set_sub_items_dirty((cls_105b48dc *)raw_self, flags);
  if (self->wrapped != (GuiComponent *)0) {
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    vtbl_ptr = *(int *)(wrapped_obj + 0xc);
    {
      vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
      vt[21].fn(wrapped_obj + (int)vt[21].adj, flags);
    }
  }
}
