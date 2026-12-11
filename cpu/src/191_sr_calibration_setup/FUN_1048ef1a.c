/* @k10d FUN_1048ef1a @ 0x1048ef1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after write_two_fields_to_struct 0x1048ef10)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1048ef1a(int param_1,uint16_t param_2)

{
  *(uint16_t *)(param_1 + 0x24) = param_2;
  return;
}
