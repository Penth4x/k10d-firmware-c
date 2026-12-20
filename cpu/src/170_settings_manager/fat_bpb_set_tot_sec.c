/* @k10d fat_bpb_set_tot_sec @ 0x1047f624
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void fat_bpb_set_tot_sec(int *param_1,uint param_2)

{
  if (param_2 < 0x10000) {
    *(char *)(*param_1 + 0x13) = (char)(param_2 & 0xffff);
    *(char *)(*param_1 + 0x14) = (char)((param_2 & 0xffff) >> 8);
    *(uint8_t *)(*param_1 + 0x20) = 0;
    *(uint8_t *)(*param_1 + 0x21) = 0;
    *(uint8_t *)(*param_1 + 0x22) = 0;
    *(uint8_t *)(*param_1 + 0x23) = 0;
  }
  else {
    *(uint8_t *)(*param_1 + 0x13) = 0;
    *(uint8_t *)(*param_1 + 0x14) = 0;
    *(char *)(*param_1 + 0x20) = (char)param_2;
    *(char *)(*param_1 + 0x21) = (char)(param_2 >> 8);
    *(char *)(*param_1 + 0x22) = (char)(param_2 >> 0x10);
    *(char *)(*param_1 + 0x23) = (char)(param_2 >> 0x18);
  }
  return;
}
