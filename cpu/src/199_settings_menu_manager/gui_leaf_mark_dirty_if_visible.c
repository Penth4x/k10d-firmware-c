/* @k10d gui_leaf_mark_dirty_if_visible @ 0x1049475a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_leaf_mark_dirty_if_visible(cls_105d67fc *raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;

  if (gui_component_is_visible((int)raw_self) != 0) {
    self->dirty = 1;
  }
}
