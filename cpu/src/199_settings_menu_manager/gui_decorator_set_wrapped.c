/* @k10d gui_decorator_set_wrapped @ 0x104947cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_set_wrapped(void *raw_self, uint32_t wrapped)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  self->wrapped = (GuiComponent *)wrapped;
}
