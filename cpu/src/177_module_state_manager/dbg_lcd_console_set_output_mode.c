/* @k10d dbg_lcd_console_set_output_mode @ 0x10485970
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_1 in a global and dispatches to one of three handlers based on its value.
 * summary:
 *   Writes the input parameter to uRam800102da. If the value is 1, 2, or 3, it calls
 *   dbg_lcd_console_set_mode_lcd, dbg_lcd_console_set_mode_ntsc,
 *   or dbg_lcd_console_set_mode_pal respectively. The callees are unnamed, so
 *   the specific subsystem is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dbg_lcd_console_set_output_mode(int param_1)

{
  uRam800102da = (uint8_t)param_1;
  if (param_1 == 1) {
    dbg_lcd_console_set_mode_lcd();
  }
  else if (param_1 == 2) {
    dbg_lcd_console_set_mode_ntsc();
  }
  else if (param_1 == 3) {
    dbg_lcd_console_set_mode_pal();
  }
  return;
}
