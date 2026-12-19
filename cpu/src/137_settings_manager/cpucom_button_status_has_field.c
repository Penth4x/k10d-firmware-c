/* @k10d cpucom_button_status_has_field @ 0x10460cd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_button_status_delete 0x10460c80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool cpucom_button_status_has_field(int param_1,int param_2)

{
  return (*(byte *)(*(int *)(param_2 * 8 + 0x105a686c/*ROM*/) + param_1 + 4) &
         *(byte *)(param_2 * 8 + 0x105a6870/*ROM*/)) != 0;
}
