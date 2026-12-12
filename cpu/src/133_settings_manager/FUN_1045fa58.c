/* @k10d FUN_1045fa58 @ 0x1045fa58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cls_105a6c6c_delete 0x1045fa1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1045fa58(int param_1,int param_2)

{
  return *(char *)(param_1 + 4 + param_2) != '\0';
}
