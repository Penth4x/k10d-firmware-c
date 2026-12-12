/* @k10d FUN_10460daa @ 0x10460daa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 137_settings_manager (address-natural: after cls_105a70a4_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
byte FUN_10460daa(int param_1,int param_2)

{
  return *(byte *)(*(int *)(param_2 * 8 + 0x105a69c4/*ROM*/) + param_1 + 4) &
         *(byte *)(param_2 * 8 + 0x105a69c8/*ROM*/);
}
