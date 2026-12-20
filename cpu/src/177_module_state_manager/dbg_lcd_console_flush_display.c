/* @k10d dbg_lcd_console_flush_display @ 0x10485842
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_flush_display(void)

{
  call_two_param_helpers(_DAT_800102bc/*SDRAM*/);
  return;
}
