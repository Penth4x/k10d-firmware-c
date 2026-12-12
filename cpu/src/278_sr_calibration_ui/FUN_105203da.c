/* @k10d FUN_105203da @ 0x105203da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after virtual_slot3_forward_105203cc 0x105203cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105203da(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = 0;
  return param_2;
}
