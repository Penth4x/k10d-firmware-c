/* @k10d FUN_104e1294 @ 0x104e1294
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 78 bytes)
 * unit: 251_buffer_state_manager (address-natural: after alloc_and_zero_small_struct_104e125e 0x104e125e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t
FUN_104e1294(uint32_t *param_1,uint param_2,uint param_3,uint32_t param_4,uint8_t param_5)

{
  uint32_t uVar1;
  
  if ((param_2 == (((uint)((int)param_2 >> 1) >> 0x1e) + param_2 & 0xfffffffc)) &&
     (param_3 == (((uint)((int)param_3 >> 1) >> 0x1e) + param_3 & 0xfffffffc))) {
    param_1[3] = param_2;
    param_1[4] = param_3;
    *param_1 = param_4;
    *(uint8_t *)(param_1 + 1) = param_5;
    param_1[5] = 0;
    param_1[2] = param_1[3];
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
