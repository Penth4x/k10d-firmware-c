/* @k10d FUN_104aa1aa @ 0x104aa1aa
 * unit: 207_settings_registry (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t top_lcd_ctrl_get_pkt_x_field0(int param_1)

{
  return *(uint32_t *)(param_1 + 0x3c);
}
