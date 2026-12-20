/* @k10d ura3_menu_get_ok_flag @ 0x104894f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t ura3_menu_get_ok_flag(int param_1)

{
  return *(uint8_t *)(param_1 + 0x50);
}
