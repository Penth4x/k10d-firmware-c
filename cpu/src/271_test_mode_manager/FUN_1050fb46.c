/* @k10d FUN_1050fb46 @ 0x1050fb46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 262 bytes)
 * unit: 271_test_mode_manager (address-natural: after dispatch_two_virtual_flags_1050fac2 0x1050fac2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1050fb46(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 0) {
    iVar2 = *(int *)(param_1 + 0x84);
    iVar1 = iVar2 + -0x20;
    *(int *)(param_1 + 0x84) = iVar1;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x8c);
    iVar1 = iVar2 + -0x20;
    *(int *)(param_1 + 0x8c) = iVar1;
  }
  **(uint32_t **)(param_1 + 0x7ec) = 1;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 4) = *(uint16_t *)(param_1 + 0xfe);
  *(short *)(*(int *)(param_1 + 0x7ec) + 4) = *(short *)(param_1 + 0xfe) + -0x20;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 6) = *(uint16_t *)(param_1 + 0x100);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 8) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 10) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0xc) = *(uint16_t *)(param_1 + 0xfe);
  *(int *)(*(int *)(param_1 + 0x7ec) + 0x10) = iVar2;
  *(uint32_t *)(*(int *)(param_1 + 0x7ec) + 0x14) = *(uint32_t *)(param_1 + 0x88);
  *(int *)(*(int *)(param_1 + 0x7ec) + 0x18) = iVar1;
  *(uint32_t *)(*(int *)(param_1 + 0x7ec) + 0x1c) = *(uint32_t *)(param_1 + 0xf4);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x24) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x26) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x28) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x2a) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x2c) = 0xff80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x2e) = 0xff80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x30) = 0xff80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x32) = 0xff80;
  return;
}
