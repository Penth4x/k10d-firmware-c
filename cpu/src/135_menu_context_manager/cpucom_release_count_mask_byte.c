/* @k10d cpucom_release_count_mask_byte @ 0x104602a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
byte cpucom_release_count_mask_byte(int param_1,int param_2,byte param_3)

{
  return *(byte *)(param_1 + 4 + param_2) & param_3;
}
