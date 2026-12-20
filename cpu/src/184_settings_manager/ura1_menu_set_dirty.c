/* @k10d ura1_menu_set_dirty @ 0x10488906
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ura1_menu_set_dirty(void *param_1,uint8_t param_2)

{
  *(uint8_t *)((int)param_1 + 0x52) = param_2;
  return;
}
