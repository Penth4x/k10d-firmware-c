/* @k10d key_check_screen_reset_state @ 0x1048acd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void key_check_screen_reset_state(uint32_t param_x0)

{
  key_check_screen_clear_counters((int)(param_x0));
  return;
}
