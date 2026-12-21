/* @k10d FUN_104aa01e @ 0x104aa01e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 207_settings_registry (address-natural: after call_helper_with_offset_pointer_104aa00e 0x104aa00e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void top_lcd_ctrl_set_timer_ms(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x14) = param_2;
  return;
}
