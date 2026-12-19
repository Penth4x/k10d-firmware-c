/* @k10d cpucom_batt_info_data_ptr @ 0x1045d466
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 131_settings_manager (address-natural: after cpucom_batt_info_copy_out 0x1045d458)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cpucom_batt_info_data_ptr(int param_1)

{
  return param_1 + 4;
}
