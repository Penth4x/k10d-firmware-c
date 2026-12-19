/* @k10d gui_rounded_rect_clamp_min_size @ 0x1049566c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_rounded_rect_delete 0x10495634)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void gui_rounded_rect_clamp_min_size(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  if (*param_2 < 8) {
    *param_2 = 8;
  }
  if (*param_3 < 8) {
    *param_3 = 8;
  }
  return;
}
