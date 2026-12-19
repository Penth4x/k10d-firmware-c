/* @k10d gui_box_set_fill_color @ 0x10494b88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_box_set_fill_color(uint32_t *raw_self, uint32_t color)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;

  store_value_at_offset_0x24_1048d938(*raw_self, color);
  self->dirty = 1;
}
