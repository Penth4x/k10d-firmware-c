/* @k10d cpucom_pkt_u_copy_out @ 0x10460b02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void cpucom_pkt_u_copy_out(int param_1,uint8_t *param_2)

{
  *param_2 = *(uint8_t *)(param_1 + 4);
  return;
}
