/* @k10d FUN_10521fd2 @ 0x10521fd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 280_settings_manager (address-natural: after invoke_virtual_slot_two_on_two_members_10521f7c 0x10521f7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10521fd2(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  if (*(int *)(param_1 + 0xc) != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0xc) + 0x18) = param_2;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x10) + 0x2c) = param_2;
  }
  return;
}
