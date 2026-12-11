/* @k10d FUN_1048f94e @ 0x1048f94e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 192_sr_cal_transfer (address-natural: after read_display_on_flag 0x1048f948)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_1048f94e(int param_1)

{
  return *(char *)(param_1 + 0x35) == '\x02';
}
