/* @k10d cpucom_temp_pkt_data_ptr @ 0x104606b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cpucom_temp_pkt_data_ptr(int param_1)

{
  return param_1 + 4;
}
