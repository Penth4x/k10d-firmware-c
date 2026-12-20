/* @k10d fat_bpb_set_hidden_sec @ 0x1047f6c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 171_settings_registry (address-natural: after fat_bpb_set_media 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void fat_bpb_set_hidden_sec(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0x1c) = (char)param_2;
  *(char *)(*param_1 + 0x1d) = (char)((uint)param_2 >> 8);
  *(char *)(*param_1 + 0x1e) = (char)((uint)param_2 >> 0x10);
  *(char *)(*param_1 + 0x1f) = (char)((uint)param_2 >> 0x18);
  return;
}
