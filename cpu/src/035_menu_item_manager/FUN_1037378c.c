/* @k10d FUN_1037378c @ 0x1037378c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 035_menu_item_manager (address-natural: after dispatch_state_transition_103736b8 0x103736b8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1037378c(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if (((*(short *)(param_1 + 0x30) == *(short *)(param_1 + 0x2c)) &&
      (*(short *)(param_1 + 0x32) == *(short *)(param_1 + 0x2e))) &&
     (*(char *)(param_1 + 0x1c) == '\0')) {
    uVar1 = 0;
  }
  return uVar1;
}
