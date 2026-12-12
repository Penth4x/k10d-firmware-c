/* @k10d FUN_103c0534 @ 0x103c0534
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 054_settings_menu_manager (address-natural: after dispatch_virtual_slot_two_sequence 0x103c0284)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x103c056e) overlaps instruction at (ram,0x103c056c)
    */

uint8_t FUN_103c0534(int param_1)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x31) = 0;
  iVar1 = *(int *)(param_1 + 0x1c);
  if (iVar1 == 0x1020011) {
    *(uint8_t *)(param_1 + 0x31) = 3;
  }
  else if (((iVar1 == 0x1020046) || (iVar1 == 0x1020043)) || (iVar1 == 0x1020037)) {
    *(uint8_t *)(param_1 + 0x31) = 4;
  }
  return *(uint8_t *)(param_1 + 0x31);
}
