/* @k10d FUN_10477a34 @ 0x10477a34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 167_settings_manager (address-natural: after FUN_1047796e 0x1047796e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
short FUN_10477a34(int param_1)

{
  return (*(byte *)(param_1 + 8) - 0x30) * 100 + (*(byte *)(param_1 + 9) - 0x30) * 10 +
         (*(byte *)(param_1 + 10) - 0x30);
}
