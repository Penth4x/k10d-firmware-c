/* @k10d FUN_10460df2 @ 0x10460df2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cls_105a70a4_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
byte FUN_10460df2(int param_1,int param_2,byte param_3)

{
  return *(byte *)(param_1 + 4 + param_2) & param_3;
}
