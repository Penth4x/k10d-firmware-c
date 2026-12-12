/* @k10d FUN_104e031a @ 0x104e031a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 250_param_node_manager (address-natural: after invoke_virtual_slot_2_on_member 0x104e0290)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e031a(int *param_1,int param_2)

{
  *param_1 = param_2;
  param_1[0x13] = param_2 + -0xc;
  return;
}
