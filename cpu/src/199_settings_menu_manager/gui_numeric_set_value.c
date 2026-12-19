/* @k10d gui_numeric_set_value @ 0x1049569e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_numeric_set_value(uint32_t *param_1,uint16_t param_2)

{
  FUN_1048f148((int)(*param_1),param_2);
  *(uint8_t *)((int)param_1 + 9) = 1;
  return;
}
