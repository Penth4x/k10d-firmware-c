/* @k10d FUN_104e0324 @ 0x104e0324
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 250_param_node_manager (address-natural: after invoke_virtual_slot_2_on_member 0x104e0290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e0324(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  return;
}
