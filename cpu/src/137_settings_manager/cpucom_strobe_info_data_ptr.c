/* @k10d cpucom_strobe_info_data_ptr @ 0x10460598
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_has_field 0x10460538)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cpucom_strobe_info_data_ptr(int param_1)

{
  return param_1 + 4;
}
