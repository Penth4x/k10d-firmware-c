/* @k10d gui_numeric_set_value @ 0x1049569e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_numeric_set_value(uint32_t *raw_self, uint16_t value)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  FUN_1048f148((int)(*raw_self), value);
  self->dirty = 1;
}
