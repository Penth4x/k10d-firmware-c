/* @k10d gui_popup_update_and_close @ 0x10494e84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_update_and_close(cls_105b4dac *raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;

  gui_container_update_children((cls_105b47b4 *)raw_self);
  if (self->popup_open != '\0') {
    gui_popup_notify_listener((int)raw_self);
    self->popup_open = 0;
  }
}
