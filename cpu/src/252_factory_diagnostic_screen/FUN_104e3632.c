/* @k10d FUN_104e3632 @ 0x104e3632
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after call_subroutine_on_field 0x104e361e)
 * purpose:
 *   Reached from the candidate only through 4 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e3632(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x16) != '\0') && (*(char *)(param_1 + 0x17) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}
