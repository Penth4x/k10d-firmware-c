/* @k10d FUN_104e1658 @ 0x104e1658
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 251_buffer_state_manager (address-natural: after init_object_state_and_flags 0x104e15f8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104e1658(int param_1,int param_2,int param_3)

{
  uint uVar1;
  
  uVar1 = 0;
  if (0 < param_3) {
    do {
      *(uint8_t *)(param_2 + uVar1) = *(uint8_t *)(param_1 + uVar1 * 2);
      uVar1 = uVar1 + 1 & 0xff;
    } while ((int)uVar1 < param_3);
  }
  *(uint8_t *)(param_2 + param_3) = 0;
  return param_3;
}
