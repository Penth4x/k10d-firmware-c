/* @k10d cpucom_button_status_get_field @ 0x10460cb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_button_status_delete 0x10460c80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int cpucom_button_status_get_field(int param_1,int param_2)

{
  param_2 = param_2 * 8;
  return (int)(uint)(*(byte *)(*(int *)(param_2 + 0x105a686c/*ROM*/) + param_1 + 4) &
                    *(byte *)(param_2 + 0x105a6870/*ROM*/)) >> (*(byte *)(param_2 + 0x105a6871/*ROM*/) & 0x1f);
}
