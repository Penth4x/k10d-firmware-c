/* @k10d FUN_104ab006 @ 0x104ab006
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 138 bytes)
 * unit: 210_settings_manager (address-natural: after init_struct_with_two_helpers 0x104aaf72)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void usb_dma_channel_start_rx(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint param_4)

{
  uint uVar1;
  ushort uVar2;
  
  *(ushort *)param_1[0x12] = *(ushort *)param_1[0x12] & 0x7fff;
  *(ushort *)param_1[0x12] = *(ushort *)param_1[0x12] | 0x800;
  do {
  } while ((*(volatile ushort *)param_1[0x11] & 0x8000) != 0);
  uVar1 = param_4 + 3 & 0xfffffffc;
  *(uint32_t *)*param_1 = 6;
  *(uint *)param_1[5] = uVar1;
  *(uint *)param_1[3] = param_4;
  *(uint16_t *)param_1[0x10] = 0x823;
  *(uint32_t *)param_1[0x13] = param_3;
  *(uint32_t *)param_1[0x14] = param_2;
  uVar2 = 2;
  if ((param_4 & 0x1f) == 0) {
    uVar2 = 5;
  }
  *(uint *)param_1[0x17] = uVar1;
  *(uint32_t *)*param_1 = 0x20004;
  *(ushort *)param_1[0x12] = uVar2 | 0xa140;
  return;
}
