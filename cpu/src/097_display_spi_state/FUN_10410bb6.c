/* @k10d FUN_10410bb6 @ 0x10410bb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 097_display_spi_state (address-natural: after measure_and_calibrate_sensor_timing 0x104108c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10410bb6(int param_1)

{
  return *(uint8_t *)(param_1 + 0x9f);
}
