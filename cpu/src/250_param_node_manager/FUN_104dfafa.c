/* @k10d FUN_104dfafa @ 0x104dfafa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 250_param_node_manager (address-natural: after FUN_104dfad6 0x104dfad6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104dfafa(int param_1,uint16_t param_2)

{
  if (*(int *)(param_1 + 0x2c) != 0) {
    *(uint16_t *)(*(int *)(param_1 + 0x2c) + 0x10) = param_2;
  }
  return;
}
