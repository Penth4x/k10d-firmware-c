/* @k10d fat_bpb_set_rsvd_sec_cnt @ 0x1047f5fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after fat_bpb_set_oem_name 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void fat_bpb_set_rsvd_sec_cnt(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0xe) = (char)param_2;
  *(char *)(*param_1 + 0xf) = (char)((uint)param_2 >> 8);
  return;
}
