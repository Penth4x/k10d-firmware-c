/* @k10d dbg_lcd_console_open @ 0x1048599c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three adjacent helper functions in sequence, passing param_1 to the middle one.
 * summary:
 *   The function is a thin wrapper that calls dbg_lcd_console_init_fb_pools with no arguments,
 *   then dbg_lcd_console_set_output_mode with param_1, and finally dbg_lcd_console_enable_panel
 *   with no arguments. No local state is modified and no return value is produced. The
 *   specific subsystem or behavior cannot be determined because none of the callees have
 *   verified names or known purposes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dbg_lcd_console_open(uint32_t param_1)

{
  dbg_lcd_console_init_fb_pools();
  dbg_lcd_console_set_output_mode(param_1);
  dbg_lcd_console_enable_panel();
  return;
}
