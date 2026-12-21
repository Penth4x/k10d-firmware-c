/* @k10d FUN_104aaf94 @ 0x104aaf94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 114 bytes)
 * unit: 210_settings_manager (address-natural: after init_struct_with_two_helpers 0x104aaf72)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void usb_dma_channel_start_tx(uint32_t *param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  *(ushort *)param_1[9] = *(ushort *)param_1[9] & 0x7fff;
  *(ushort *)param_1[9] = *(ushort *)param_1[9] | 0x800;
  do {
  } while ((*(volatile ushort *)param_1[8] & 0x8000) != 0);
  *(uint32_t *)*param_1 = 6;
  *(int *)param_1[4] = param_4;
  *(uint16_t *)param_1[7] = 0x813;
  *(uint32_t *)param_1[10] = param_2;
  *(uint32_t *)param_1[0xb] = param_3;
  *(uint *)param_1[0xe] = param_4 + 3U & 0xfffffffc;
  *(uint32_t *)*param_1 = 0x40002;
  *(uint16_t *)param_1[9] = 0xa04a;
  return;
}
