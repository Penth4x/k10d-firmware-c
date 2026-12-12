/* @k10d FUN_1045f73e @ 0x1045f73e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after read_two_byte_value_at_offset_1045f6ea 0x1045f6ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045f73e(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x20;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + param_1 + 4);
  } while (iVar1 != 0);
  return;
}
