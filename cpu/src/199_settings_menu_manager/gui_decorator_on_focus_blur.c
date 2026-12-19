/* @k10d gui_decorator_on_focus_blur @ 0x10494864
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1, then calls a helper
 *   function.
 * summary:
 *   The function dereferences a pointer at offset 0x48 of param_1 to get an object, then
 *   calls virtual slot 8 (offset 0x44) on that object with a this-adjusted pointer. It then
 *   calls gui_item_on_focus_blur with the original param_1. The specific subsystem
 *   or camera role is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_on_focus_blur(cls_105b4ad4 *raw_self)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int wrapped_obj;
  int vtbl_ptr;

  if (self->wrapped != (GuiComponent *)0) {
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    vtbl_ptr = *(int *)(wrapped_obj + 0xc);
    {
      vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
      vt[8].fn(wrapped_obj + (int)vt[8].adj);
    }
  }
  gui_item_on_focus_blur((cls_105b48dc *)raw_self);
}
