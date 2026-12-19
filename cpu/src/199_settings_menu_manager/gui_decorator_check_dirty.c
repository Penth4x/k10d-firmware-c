/* @k10d gui_decorator_check_dirty @ 0x104949c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_check_dirty(cls_105b4ad4 *raw_self)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int wrapped_obj;
  int vtbl_ptr;

  if (gui_component_is_dirty((int)raw_self) == 0) {
    if (self->wrapped != (GuiComponent *)0) {
      wrapped_obj = (int)(uintptr_t)self->wrapped;
      vtbl_ptr = *(int *)(wrapped_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[22].fn(wrapped_obj + (int)vt[22].adj);
      }
    }
  }
}
