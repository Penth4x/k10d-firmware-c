/* @k10d fat_bpb_set_sec_per_trk @ 0x1047f6a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 171_settings_registry (address-natural: after fat_bpb_set_media 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void fat_bpb_set_sec_per_trk(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0x18) = (char)param_2;
  *(char *)(*param_1 + 0x19) = (char)((uint)param_2 >> 8);
  return;
}
