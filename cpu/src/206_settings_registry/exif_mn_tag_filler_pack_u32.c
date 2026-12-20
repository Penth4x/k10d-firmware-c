/* @k10d FUN_104a725c @ 0x104a725c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 206_settings_registry (address-natural: after write_two_byte_value_104a7246 0x104a7246)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void exif_mn_tag_filler_pack_u32(uint32_t param_1,uint8_t *param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  if (param_4 == 0) {
    *param_2 = (char)param_3;
    param_2[1] = (char)(param_3 >> 8);
    iVar1 = 0x10;
    uVar2 = param_3 >> 0x18;
  }
  else {
    *param_2 = (char)(param_3 >> 0x18);
    param_2[1] = (char)(param_3 >> 0x10);
    iVar1 = 8;
    uVar2 = param_3;
  }
  param_2[2] = (char)(param_3 >> iVar1);
  param_2[3] = (char)uVar2;
  return;
}
