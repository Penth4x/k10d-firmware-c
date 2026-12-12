/* @k10d FUN_10427d64 @ 0x10427d64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 107_settings_manager (address-natural: after set_next_pointer_if_null 0x10427d4c)
 * purpose:
 *   Reached from the candidate only through 75 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_10427d64(int param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = *(int *)(param_1 + 4) == param_2;
  if (bVar1) {
    *(uint32_t *)(param_1 + 4) = 0;
  }
  return bVar1;
}
