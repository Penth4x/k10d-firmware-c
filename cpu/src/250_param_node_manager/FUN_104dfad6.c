/* @k10d FUN_104dfad6 @ 0x104dfad6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 250_param_node_manager (address-natural: after cls_105bbeb0_delete 0x104dfab4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t
FUN_104dfad6(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6)

{
  *(uint32_t *)(param_1 + 0x38) = param_2;
  *(uint32_t *)(param_1 + 0x34) = param_4;
  *(uint32_t *)(param_1 + 0x3c) = param_3;
  *(uint32_t *)(param_1 + 0x30) = param_5;
  *(uint32_t *)(param_1 + 0x2c) = param_6;
  return 1;
}
