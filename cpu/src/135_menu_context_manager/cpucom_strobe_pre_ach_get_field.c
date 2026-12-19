/* @k10d cpucom_strobe_pre_ach_get_field @ 0x1046008a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_delete 0x10460054)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t cpucom_strobe_pre_ach_get_field(int param_1,int param_2)

{
  return *(uint8_t *)(param_1 + 4 + param_2);
}
