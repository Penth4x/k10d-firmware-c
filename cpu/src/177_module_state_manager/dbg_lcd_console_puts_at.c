/* @k10d dbg_lcd_console_puts_at @ 0x10485e22
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the last three arguments to the second one.
 * summary:
 *   The function first calls dbg_lcd_console_set_cursor with no arguments. It then calls
 *   dbg_lcd_console_puts, forwarding param_3, param_4, and param_5 (cast to a void
 *   pointer). The function returns void and performs no other operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dbg_lcd_console_puts_at(uint32_t param_1,uint32_t param_2,char *param_3,uint32_t param_4,
                 ushort param_5)
{
  dbg_lcd_console_set_cursor((uint32_t)param_1, (uint32_t)param_2);
  dbg_lcd_console_puts(param_3,param_4,(void *)(uint)param_5);
  return;
}
