/* @k10d dbg_lcd_console_clear_line @ 0x10485f16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dbg_lcd_console_clear_line(uint32_t param_1,uint32_t param_2)

{
  dbg_lcd_console_fill_line(param_1,param_2,0x20,7,0xffff);
  return;
}
