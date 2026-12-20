/* @k10d fat_bpb_set_sec_per_clus @ 0x1047f5f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void fat_bpb_set_sec_per_clus(int *param_1,uint8_t param_2)

{
  *(uint8_t *)(*param_1 + 0xd) = param_2;
  return;
}
