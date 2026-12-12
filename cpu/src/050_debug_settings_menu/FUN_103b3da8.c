/* @k10d FUN_103b3da8 @ 0x103b3da8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 224 bytes)
 * unit: 050_debug_settings_menu (address-natural: after call_three_init_helpers_103b3d7a 0x103b3d7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103b3da8(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x40);
  uVar1 = 0;
  if (iVar2 == 0) {
    switch(*(uint8_t *)(param_1 + 0x44)) {
    case 0:
    case 5:
      uVar1 = 0x2040008;
      break;
    case 1:
    case 6:
      uVar1 = 0x2040009;
      break;
    case 2:
      uVar1 = 0x204000a;
      break;
    case 3:
      uVar1 = 0x204000b;
      break;
    case 4:
    case 7:
      uVar1 = 0x204000c;
      break;
    case 8:
      uVar1 = 0x204000d;
    }
  }
  else if (iVar2 == 1) {
    switch(*(uint8_t *)(param_1 + 0x44)) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 7:
    case 8:
      uVar1 = 0x2040006;
      break;
    case 1:
    case 3:
    case 6:
      uVar1 = 0x2040007;
    }
  }
  else if (iVar2 == 2) {
    switch(*(uint8_t *)(param_1 + 0x44)) {
    case 0:
    case 2:
    case 5:
      uVar1 = 0x204000e;
      break;
    case 1:
    case 3:
    case 6:
      uVar1 = 0x204000f;
      break;
    case 4:
    case 7:
      uVar1 = 0x2040010;
      break;
    case 8:
      uVar1 = 0x2040011;
    }
  }
  else if (iVar2 == 3) {
    switch(*(uint8_t *)(param_1 + 0x44)) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 7:
      uVar1 = 0x2040012;
      break;
    case 1:
    case 3:
    case 6:
      uVar1 = 0x2040013;
      break;
    case 8:
      uVar1 = 0x2040014;
    }
  }
  return uVar1;
}
