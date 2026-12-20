/* @k10d FUN_104a71fe @ 0x104a71fe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 206_settings_registry (address-natural: after initialize_parameter_table 0x104a7102)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_mn_tag_filler_get_sensor_dim(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 0x60) + 0x202c);
  }
  else if (param_2 == 1) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 0x60) + 0x2030);
  }
  return uVar1;
}
