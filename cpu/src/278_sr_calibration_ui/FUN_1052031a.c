/* @k10d FUN_1052031a @ 0x1052031a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 278_sr_calibration_ui (address-natural: after virtual_slot3_forward_1052030c 0x1052030c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1052031a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = 0;
  return param_2;
}
