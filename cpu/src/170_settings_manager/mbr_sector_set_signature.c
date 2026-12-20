/* @k10d mbr_sector_set_signature @ 0x1047f46a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 170_settings_manager (address-natural: after mbr_sector_set_boot_code 0x1047f3ce)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void mbr_sector_set_signature(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  *(uint8_t *)(iVar1 + 0x1fe) = 0x55;
  *(uint8_t *)(iVar1 + 0x1ff) = 0xaa;
  return;
}
