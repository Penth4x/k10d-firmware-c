/* @k10d FUN_104e07ca @ 0x104e07ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bce58_delete 0x104e0792)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t
FUN_104e07ca(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
            ,uint32_t param_6,uint32_t param_7)

{
  *(uint32_t *)(param_1 + 0x14) = param_3;
  *(uint32_t *)(param_1 + 0x24) = param_2;
  *(uint32_t *)(param_1 + 0x10) = param_4;
  *(uint32_t *)(param_1 + 0x28) = param_5;
  *(uint32_t *)(param_1 + 0x18) = param_6;
  *(uint32_t *)(param_1 + 0x2c) = param_7;
  return 1;
}
