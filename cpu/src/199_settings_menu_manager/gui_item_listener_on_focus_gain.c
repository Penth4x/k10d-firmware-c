/* @k10d gui_item_listener_on_focus_gain @ 0x104946a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_listener_on_focus_gain(int raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int listener_ptr;

  listener_ptr = (int)(uintptr_t)self->listener;
  if (listener_ptr != 0) {
    {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)listener_ptr);
      vt[3].fn((int)listener_ptr + (int)vt[3].adj, self->base.component_id);
    }
  }
}
