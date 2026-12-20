/* @k10d sd_card_formatter_calc_au_offset @ 0x10482a6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

short sd_card_formatter_calc_au_offset(uint32_t param_1,short param_2,short param_3)

{
  return param_3 * 2 + param_2;
}
