/* @k10d gui_decorator_render @ 0x104948ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1, then calls a helper with
 *   param_1.
 * summary:
 *   Reads a pointer from param_1+0x48, then dereferences it to get an object pointer
 *   (iVar1). Performs a Cfront-style virtual call on slot 10 (offset 0x54) of that object,
 *   passing the this-adjusted pointer. Finally calls gui_item_render with
 *   the original param_1. The specific subsystem is not identifiable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_render(cls_105b4ad4 *raw_self)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int wrapped_obj;
  int vtbl_ptr;

  if (self->wrapped != (GuiComponent *)0) {
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    vtbl_ptr = *(int *)(wrapped_obj + 0xc);
    {
      vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
      vt[10].fn(wrapped_obj + (int)vt[10].adj);
    }
  }
  gui_item_render((cls_105b48dc *)raw_self);
}
