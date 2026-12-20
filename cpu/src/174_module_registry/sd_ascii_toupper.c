/* @k10d sd_ascii_toupper @ 0x10480be4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 174_module_registry (address-natural: after sd_file_info_assign 0x10480b8c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint sd_ascii_toupper(uint param_1)

{
  if ((0x60 < (int)param_1) && ((int)param_1 < 0x7b)) {
    param_1 = param_1 - 0x20 & 0xff;
  }
  return param_1;
}
