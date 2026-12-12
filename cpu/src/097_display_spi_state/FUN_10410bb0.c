/* @k10d FUN_10410bb0 @ 0x10410bb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after measure_and_calibrate_sensor_timing 0x104108c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10410bb0(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x9e) = param_2;
  return;
}
