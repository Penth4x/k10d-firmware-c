/* @k10d FUN_104df918 @ 0x104df918
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 250_param_node_manager (address-natural: after reset_vtable_and_free_if_owned_104df8f6 0x104df8f6)
 * purpose:
 *   Reached from the candidate only through 18 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t
FUN_104df918(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
            uint32_t param_5,uint32_t param_6)

{
  param_1[4] = param_6;
  param_1[1] = param_3;
  param_1[3] = param_2;
  *param_1 = param_4;
  param_1[2] = param_5;
  return 1;
}
