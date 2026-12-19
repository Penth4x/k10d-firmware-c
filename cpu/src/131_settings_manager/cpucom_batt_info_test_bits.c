/* @k10d cpucom_batt_info_test_bits @ 0x1045d476
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 131_settings_manager (address-natural: after cpucom_batt_info_copy_out 0x1045d458)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool cpucom_batt_info_test_bits(int param_1,int param_2,byte param_3)

{
  return (*(byte *)(param_1 + 4 + param_2) & param_3) != 0;
}
