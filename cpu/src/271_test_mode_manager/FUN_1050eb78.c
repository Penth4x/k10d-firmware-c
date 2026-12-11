/* @k10d FUN_1050eb78 @ 0x1050eb78
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 102 bytes)
 * unit: 271_test_mode_manager (address-natural: after set_field_and_invoke_virtual_1050eb50 0x1050eb50)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050eb78(int param_1,uint32_t param_2)

{
  uint uVar1;
  
  *(uint32_t *)(param_1 + 0x58) = param_2;
  uVar1 = (uint)*(ushort *)(param_1 + 0x850) * (uint)*(ushort *)(param_1 + 0x852);
  *(uint32_t *)(param_1 + 0x758) = 2;
  *(uint32_t *)(param_1 + 0x75c) = *(uint32_t *)(param_1 + 0x58);
  *(uint *)(param_1 + 0x760) = *(int *)(param_1 + 0x58) + uVar1;
  *(uint *)(param_1 + 0x764) = *(int *)(param_1 + 0x58) + uVar1 + (uVar1 >> 2);
  *(uint16_t *)(param_1 + 0x768) = *(uint16_t *)(param_1 + 0x850);
  *(uint16_t *)(param_1 + 0x76a) = *(uint16_t *)(param_1 + 0x852);
  *(uint16_t *)(param_1 + 0x76c) = *(uint16_t *)(param_1 + 0x850);
  *(uint16_t *)(param_1 + 0x76e) = 0;
  *(uint16_t *)(param_1 + 0x770) = 0;
  return;
}
