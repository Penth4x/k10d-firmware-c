/* @k10d cpucom_pkt_x_has_field @ 0x10460bd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_x_get_field 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool cpucom_pkt_x_has_field(int param_1,int param_2)

{
  return (*(byte *)(*(int *)(param_2 * 8 + 0x105a684c/*ROM*/) + param_1 + 4) &
         *(byte *)(param_2 * 8 + 0x105a6850/*ROM*/)) != 0;
}
