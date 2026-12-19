/* @k10d gui_item_listener_get_default_focus @ 0x1049467c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_item_listener_get_default_focus(int raw_self, uint32_t arg)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int listener_ptr;
  uint32_t result;

  listener_ptr = (int)(uintptr_t)self->listener;
  if (listener_ptr == 0) {
    result = 0;
  } else {
    {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)listener_ptr);
      result = (uint32_t)vt[2].fn((int)listener_ptr + (int)vt[2].adj, arg);
    }
  }
  return result;
}
