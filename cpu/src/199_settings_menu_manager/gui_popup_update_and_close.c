/* @k10d gui_popup_update_and_close @ 0x10494e84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_popup_update_and_close(cls_105b4dac *param_1)

{
  gui_container_update_children((cls_105b47b4 *)param_1);
  if (param_1->field_0xac != '\0') {
    gui_popup_notify_listener((int)param_1);
    param_1->field_0xac = 0;
  }
  return;
}
