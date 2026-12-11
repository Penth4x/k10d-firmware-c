/* @k10d FUN_1052affe @ 0x1052affe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 124 bytes)
 * unit: 285_event_queue_manager (address-natural: after pop_stack_frame_and_swap 0x1052aefc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1052affe(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = *param_1 + 0x2e;
  param_1[*param_1 * 6 + 1] = iVar1;
  param_1[*param_1 * 6 + 3] = param_2;
  param_1[*param_1 * 6 + 4] = param_3;
  param_1[*param_1 * 6 + 5] = param_4;
  *(uint8_t *)(param_1 + *param_1 * 6 + 2) = 0;
  *(uint8_t *)(param_1 + *param_1 * 6 + 6) = 0;
  *(uint8_t *)((int)param_1 + *param_1 * 0x18 + 0x19) = 0;
  *(uint8_t *)((int)param_1 + *param_1 * 0x18 + 0x1a) = 0;
  *param_1 = *param_1 + 1;
  return iVar1;
}
