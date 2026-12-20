/* @k10d dbg_lcd_console_putc_at @ 0x10485de0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the last three parameters to the second one.
 * summary:
 *   The function first calls dbg_lcd_console_set_cursor with no arguments. It then calls
 *   dbg_lcd_console_putc, forwarding param_3, param_4, and param_5. The specific
 *   roles of these callees are unknown, so the function acts as a simple wrapper or
 *   sequence of two operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dbg_lcd_console_putc_at(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5)
{
  dbg_lcd_console_set_cursor((uint32_t)param_1, (uint32_t)param_2);
  dbg_lcd_console_putc(param_3,param_4,param_5);
  return;
}
