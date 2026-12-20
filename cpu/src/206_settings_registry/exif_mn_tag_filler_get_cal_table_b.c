/* @k10d FUN_104a7066 @ 0x104a7066
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after compute_bitwise_not_offset 0x104a6ffa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint16_t exif_mn_tag_filler_get_cal_table_b(int param_1,int param_2)

{
  return *(uint16_t *)(*(int *)(*(int *)(param_1 + 100) + 0x34) + param_2 * 2);
}
