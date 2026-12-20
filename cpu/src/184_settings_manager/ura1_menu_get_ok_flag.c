/* @k10d ura1_menu_get_ok_flag @ 0x104888cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t ura1_menu_get_ok_flag(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 0x4c);
}
