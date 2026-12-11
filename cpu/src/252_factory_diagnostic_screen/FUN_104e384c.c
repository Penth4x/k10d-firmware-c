/* @k10d FUN_104e384c @ 0x104e384c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after build_and_write_param_struct 0x104e36da)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e384c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return 1;
}
