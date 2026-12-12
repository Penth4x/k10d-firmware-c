/* @k10d FUN_104934ce @ 0x104934ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 197_settings_registry (address-natural: after iterate_vtable_callback 0x10493484)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104934ce(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 100) = param_2;
  return;
}
