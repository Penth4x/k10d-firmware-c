/* @k10d gui_drawable_set_surface @ 0x1048cc92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_drawable_set_surface(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 0x1c) = param_2;
  return;
}
