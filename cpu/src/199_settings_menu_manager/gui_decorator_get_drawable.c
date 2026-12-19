/* @k10d gui_decorator_get_drawable @ 0x10494962
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_get_drawable(cls_105b4ad4 *raw_self)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int result;
  int wrapped_obj;
  int vtbl_ptr;

  result = gui_component_get_drawable((uint32_t *)raw_self);
  if ((result == 0) && (self->wrapped != (GuiComponent *)0)) {
    wrapped_obj = (int)(uintptr_t)self->wrapped;
    vtbl_ptr = *(int *)(wrapped_obj + 0xc);
    {
      vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
      vt[18].fn(wrapped_obj + (int)vt[18].adj);
    }
  }
}
