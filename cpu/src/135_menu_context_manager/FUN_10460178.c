/* @k10d FUN_10460178 @ 0x10460178
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cls_105a6e1c_delete 0x1046013a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_10460178(int param_1,int param_2)

{
  return *(char *)(param_1 + 4 + param_2) != '\0';
}
