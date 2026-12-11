/* @k10d FUN_1052bdda @ 0x1052bdda
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 286_sr_calibration (address-natural: after cls_105f9f74_delete 0x1052bd98)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1052bdda(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x2b72) = param_2;
  *(uint16_t *)(param_1 + 0x2b74) = param_3;
  return;
}
