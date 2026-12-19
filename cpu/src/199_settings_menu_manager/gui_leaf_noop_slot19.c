/* @k10d gui_leaf_noop_slot19 @ 0x104947c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 199_settings_menu_manager (address-natural: after gui_leaf_set_visible 0x104947b2)
 * purpose:
 *   Reached from the candidate only through 13 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t gui_leaf_noop_slot19(uint32_t raw_self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return raw_self;
}
