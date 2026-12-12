/* @k10d FUN_1045f602 @ 0x1045f602
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 133_settings_manager (address-natural: after read_two_byte_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045f602(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 5) != '\0') || (*(char *)(param_1 + 4) != '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}
