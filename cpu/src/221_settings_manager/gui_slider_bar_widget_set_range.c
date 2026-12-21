/* @k10d call_helper_and_set_byte_flag @ 0x104b77d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 221_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_slider_bar.h"

void gui_slider_bar_widget_set_range(int *param_1,uint16_t param_2,uint16_t param_3)

{
  gui_slider_bar_set_range((GuiSliderBar *)(uintptr_t)(*param_1),param_2,param_3);
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}
