/* @k10d FUN_104945de @ 0x104945de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 199_settings_menu_manager (address-natural: after notify_range_end_to_observers 0x10494596)
 * purpose:
 *   Reached from the candidate only through 5 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104945de(int param_1)

{
  return (*(byte *)(param_1 + 0x15) & *(byte *)(param_1 + 8)) != 0;
}
