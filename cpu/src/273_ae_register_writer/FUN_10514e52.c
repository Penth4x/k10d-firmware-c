/* @k10d FUN_10514e52 @ 0x10514e52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 273_ae_register_writer (address-natural: after process_entry_list_until_sentinel 0x10514de8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10514e52(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x2b8) = param_2;
  return;
}
