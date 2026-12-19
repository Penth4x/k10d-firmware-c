/* @k10d gui_item_on_focus_blur @ 0x10494432
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_on_focus_blur(cls_105b48dc *raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  if (gui_component_is_visible((int)raw_self) != 0) {
    sub_ptr = (int *)self->sub_items.begin;
    if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
      do {
        child_obj = *sub_ptr;
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
          vt[1].fn(child_obj + (int)*(short *)((char *)vt + 8), 0);
        }
        sub_ptr = sub_ptr + 1;
      } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
    }
    gui_item_listener_on_focus_blur((int)raw_self);
    self->base.dirty = 1;
  }
}
