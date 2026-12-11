/* @k10d FUN_10514e9c @ 0x10514e9c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 273_ae_register_writer (address-natural: after FUN_10514e52 0x10514e52)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10514e9c(int param_1)

{
  uint32_t uVar1;
  
  if (*(char *)(param_1 + 0x2c0) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 700);
  }
  return uVar1;
}
