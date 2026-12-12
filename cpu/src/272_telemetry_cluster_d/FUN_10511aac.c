/* @k10d FUN_10511aac @ 0x10511aac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after copy_object_fields_to_target 0x10511a36)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10511aac(int param_1)

{
  *(uint16_t *)(param_1 + 0x8cc) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2170);
  *(uint16_t *)(param_1 + 0x8ce) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2172);
  *(uint16_t *)(param_1 + 0x8d0) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2174);
  *(uint16_t *)(param_1 + 0x8d2) = *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2176);
  return;
}
