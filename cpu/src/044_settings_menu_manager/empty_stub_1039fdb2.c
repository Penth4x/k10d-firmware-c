/* @k10d empty_stub_1039fdb2 @ 0x1039fdb2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 044_settings_menu_manager (address-natural: after call_helper_with_offset_eight_1039fd9e 0x1039fd9e)
 * purpose:
 *   Reached from the candidate only through 11 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t empty_stub_1039fdb2(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
