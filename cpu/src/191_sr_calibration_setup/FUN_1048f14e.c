/* @k10d FUN_1048f14e @ 0x1048f14e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after store_three_field_record 0x1048f138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1048f14e(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x2a) = param_2;
  *(uint16_t *)(param_1 + 0x2c) = param_3;
  return;
}
