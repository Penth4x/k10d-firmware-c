/* @k10d FUN_10494608 @ 0x10494608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 199_settings_menu_manager (address-natural: after notify_range_end_to_observers 0x10494596)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10494608(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}
