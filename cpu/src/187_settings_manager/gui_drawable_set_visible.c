/* @k10d gui_drawable_set_visible @ 0x1048cc98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_drawable_set_visible(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x18) = param_2;
  return;
}
