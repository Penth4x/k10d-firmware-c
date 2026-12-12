/* @k10d FUN_1048d4d0 @ 0x1048d4d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 189_settings_manager (address-natural: after FUN_1048d4c2 0x1048d4c2)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1048d4d0(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x24) = param_2;
  return;
}
