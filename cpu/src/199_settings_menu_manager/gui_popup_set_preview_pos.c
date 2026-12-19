/* @k10d gui_popup_set_preview_pos @ 0x10494c12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_set_preview_pos(void *raw_self, void *pos_src)
{
  GuiPopupWindow *self = (GuiPopupWindow *)raw_self;
  const uint32_t *src = (const uint32_t *)pos_src;

  self->has_preview = 1;
  self->preview_pos[1] = src[1];
  self->preview_pos[0] = src[0];
}
