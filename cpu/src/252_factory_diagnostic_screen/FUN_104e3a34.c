/* @k10d FUN_104e3a34 @ 0x104e3a34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after check_virtual_slot_two_match 0x104e39fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e3a34(uint32_t *param_1)

{
  uint32_t uVar1;
  
  if (param_1[7] == 0) {
    uVar1 = *param_1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
