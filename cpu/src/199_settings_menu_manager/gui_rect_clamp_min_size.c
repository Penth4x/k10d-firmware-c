/* @k10d gui_rect_clamp_min_size @ 0x10494b72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_rect_delete 0x10494b3a)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_rect_clamp_min_size(uint32_t self, ushort *width, ushort *height)
{
  if (*width < 2) {
    *width = 2;
  }
  if (*height < 2) {
    *height = 2;
  }
}
