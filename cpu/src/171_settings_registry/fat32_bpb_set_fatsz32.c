/* @k10d fat32_bpb_set_fatsz32 @ 0x1047f8b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 171_settings_registry (address-natural: after fat32_bpb_init_defaults 0x1047f846)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void fat32_bpb_set_fatsz32(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0x24) = (char)param_2;
  *(char *)(*param_1 + 0x25) = (char)((uint)param_2 >> 8);
  *(char *)(*param_1 + 0x26) = (char)((uint)param_2 >> 0x10);
  *(char *)(*param_1 + 0x27) = (char)((uint)param_2 >> 0x18);
  return;
}
