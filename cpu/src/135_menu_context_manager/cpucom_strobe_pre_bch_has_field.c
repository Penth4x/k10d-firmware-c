/* @k10d cpucom_strobe_pre_bch_has_field @ 0x10460178
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_delete 0x1046013a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool cpucom_strobe_pre_bch_has_field(int param_1,int param_2)

{
  return *(char *)(param_1 + 4 + param_2) != '\0';
}
