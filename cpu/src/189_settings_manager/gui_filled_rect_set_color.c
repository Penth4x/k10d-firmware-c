/* @k10d gui_filled_rect_set_color @ 0x1048d4d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 189_settings_manager (address-natural: after gui_filled_rect_set_rect 0x1048d4c2)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void gui_filled_rect_set_color(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x24) = param_2;
  return;
}
