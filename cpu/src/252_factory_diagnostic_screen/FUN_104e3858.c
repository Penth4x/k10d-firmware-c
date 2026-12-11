/* @k10d FUN_104e3858 @ 0x104e3858
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after build_and_write_param_struct 0x104e36da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e3858(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x16) != '\0') && (*(char *)(param_1 + 0x17) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}
