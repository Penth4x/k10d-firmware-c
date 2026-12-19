/* @k10d cpucom_status_at_pkt_data_ptr @ 0x1046042e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 136_menu_field_manager (address-natural: after cpucom_status_at_pkt_has_field 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cpucom_status_at_pkt_data_ptr(int param_1)

{
  return param_1 + 4;
}
