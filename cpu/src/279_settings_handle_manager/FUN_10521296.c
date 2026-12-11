/* @k10d FUN_10521296 @ 0x10521296
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 386 bytes)
 * unit: 279_settings_handle_manager (address-natural: after init_struct_with_two_buffers 0x10521140)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10521296(int param_1,int param_2)

{
  int iVar1;
  
  if (param_1 != param_2) {
    iVar1 = 0x200;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1) = *(uint8_t *)(iVar1 + param_2);
    } while (iVar1 != 0);
    iVar1 = 8;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x200) = *(uint8_t *)(iVar1 + param_2 + 0x200);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x208) = *(uint8_t *)(iVar1 + param_2 + 0x208);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x20c) = *(uint8_t *)(iVar1 + param_2 + 0x20c);
    } while (iVar1 != 0);
    iVar1 = 2;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x210) = *(uint8_t *)(iVar1 + param_2 + 0x210);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x212) = *(uint8_t *)(iVar1 + param_2 + 0x212);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x216) = *(uint8_t *)(iVar1 + param_2 + 0x216);
    } while (iVar1 != 0);
    iVar1 = 4;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x21a) = *(uint8_t *)(iVar1 + param_2 + 0x21a);
    } while (iVar1 != 0);
    iVar1 = 2;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x21e) = *(uint8_t *)(iVar1 + param_2 + 0x21e);
    } while (iVar1 != 0);
    iVar1 = 2;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x220) = *(uint8_t *)(iVar1 + param_2 + 0x220);
    } while (iVar1 != 0);
    *(int *)(param_1 + 0x224) = param_1 + 0x228;
    iVar1 = 0x80;
    do {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + param_1 + 0x228) = *(uint8_t *)(iVar1 + param_2 + 0x228);
    } while (iVar1 != 0);
    *(uint8_t *)(param_1 + 0x2a8) = *(uint8_t *)(param_2 + 0x2a8);
    *(uint16_t *)(param_1 + 0x2aa) = *(uint16_t *)(param_2 + 0x2aa);
    *(uint16_t *)(param_1 + 0x2ac) = *(uint16_t *)(param_2 + 0x2ac);
    *(uint16_t *)(param_1 + 0x2ae) = *(uint16_t *)(param_2 + 0x2ae);
    *(uint16_t *)(param_1 + 0x2b0) = *(uint16_t *)(param_2 + 0x2b0);
    *(uint16_t *)(param_1 + 0x2b2) = *(uint16_t *)(param_2 + 0x2b2);
    *(uint16_t *)(param_1 + 0x2b4) = *(uint16_t *)(param_2 + 0x2b4);
    *(uint16_t *)(param_1 + 0x2b6) = *(uint16_t *)(param_2 + 0x2b6);
    *(uint32_t *)(param_1 + 0x2b8) = *(uint32_t *)(param_2 + 0x2b8);
    *(uint16_t *)(param_1 + 700) = *(uint16_t *)(param_2 + 700);
    *(uint16_t *)(param_1 + 0x2be) = *(uint16_t *)(param_2 + 0x2be);
    *(uint32_t *)(param_1 + 0x2c0) = *(uint32_t *)(param_2 + 0x2c0);
    *(uint16_t *)(param_1 + 0x2c4) = *(uint16_t *)(param_2 + 0x2c4);
    *(uint32_t *)(param_1 + 0x2c8) = *(uint32_t *)(param_2 + 0x2c8);
    *(uint32_t *)(param_1 + 0x2cc) = *(uint32_t *)(param_2 + 0x2cc);
    *(uint32_t *)(param_1 + 0x2d0) = *(uint32_t *)(param_2 + 0x2d0);
    *(uint32_t *)(param_1 + 0x2d4) = *(uint32_t *)(param_2 + 0x2d4);
    *(uint32_t *)(param_1 + 0x2d8) = *(uint32_t *)(param_2 + 0x2d8);
    *(uint32_t *)(param_1 + 0x2dc) = *(uint32_t *)(param_2 + 0x2dc);
    *(uint32_t *)(param_1 + 0x2e0) = *(uint32_t *)(param_2 + 0x2e0);
    *(uint16_t *)(param_1 + 0x2e4) = *(uint16_t *)(param_2 + 0x2e4);
    *(uint32_t *)(param_1 + 0x2e8) = *(uint32_t *)(param_2 + 0x2e8);
    *(uint32_t *)(param_1 + 0x2ec) = *(uint32_t *)(param_2 + 0x2ec);
    *(uint32_t *)(param_1 + 0x2f0) = *(uint32_t *)(param_2 + 0x2f0);
  }
  return;
}
