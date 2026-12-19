/* @k10d gui_numeric_set_range @ 0x104956ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_numeric_set_range(uint32_t *raw_self, uint32_t min_value, uint16_t max_value)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  FUN_1048f14e((int)(*raw_self), (uint16_t)(min_value), (uint16_t)(max_value));
  self->dirty = 1;
}
