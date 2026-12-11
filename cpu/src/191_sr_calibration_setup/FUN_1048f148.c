/* @k10d FUN_1048f148 @ 0x1048f148
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after store_three_field_record 0x1048f138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1048f148(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x28) = param_2;
  return;
}
