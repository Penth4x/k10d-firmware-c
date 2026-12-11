/* @k10d FUN_10410bbc @ 0x10410bbc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 097_display_spi_state (address-natural: after measure_and_calibrate_sensor_timing 0x104108c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10410bbc(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xa0;
  if (param_2 == 0) {
    iVar1 = 0xa4;
  }
  return *(uint32_t *)(iVar1 + param_1);
}
