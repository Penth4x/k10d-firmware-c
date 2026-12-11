/* @k10d FUN_1000d486 @ 0x1000d486
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 000_rtos_kernel (address-natural: after act_tsk_framewrite 0x1000d424)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1000d486(uint32_t *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar1;
  return;
}
