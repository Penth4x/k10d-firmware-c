/* @k10d gui_decorator_set_visible @ 0x10494996
 * name: model (proposed by the local model from the decompile, confidence 0.92)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 1 on a sub-object at offset 0x48, then calls the parent class's
 *   virtual slot 1.
 * summary:
 *   Reads a pointer from param_1+0x48, dereferences its vtable to get slot 1 (offset 0xc),
 *   and calls it with a this-adjustment from the vtable. Then calls
 *   gui_item_set_visible, which is virtual slot 1 of the parent class
 *   cls_105b48dc. This is a standard C++ virtual method override that delegates to a sub-
 *   object before calling the base implementation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_set_visible(int raw_self, uint32_t visible)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int wrapped_obj;
  int vtbl_ptr;

  if (self->wrapped != (GuiComponent *)0) {
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    vtbl_ptr = *(int *)(wrapped_obj + 0xc);
    {
      vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
      vt[1].fn(wrapped_obj + (int)*(short *)((char *)vt + 8), visible);
    }
  }
  gui_item_set_visible(raw_self, (uint8_t)visible);
}
