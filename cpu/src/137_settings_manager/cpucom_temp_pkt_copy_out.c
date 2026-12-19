/* @k10d cpucom_temp_pkt_copy_out @ 0x104606ae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void cpucom_temp_pkt_copy_out(int param_1,uint8_t *param_2)

{
  *param_2 = *(uint8_t *)(param_1 + 4);
  return;
}
