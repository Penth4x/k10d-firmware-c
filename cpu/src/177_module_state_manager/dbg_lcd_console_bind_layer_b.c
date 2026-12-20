/* @k10d dbg_lcd_console_bind_layer_b @ 0x10485858
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dbg_lcd_console_bind_layer_b(void)

{
  write_three_config_values(_DAT_800102bc/*SDRAM*/,uRam800102b0);
  display_set_layer_b_frame(_DAT_800102bc/*SDRAM*/,_DAT_800102a0/*SDRAM*/);
  return;
}
