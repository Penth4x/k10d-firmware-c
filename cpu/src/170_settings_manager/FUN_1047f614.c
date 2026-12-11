/* @k10d FUN_1047f614 @ 0x1047f614
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 170_settings_manager (address-natural: after copy_eight_bytes_from_source 0x1047f5d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1047f614(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0x11) = (char)param_2;
  *(char *)(*param_1 + 0x12) = (char)((uint)param_2 >> 8);
  return;
}
