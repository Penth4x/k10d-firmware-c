/* @k10d FUN_10476cca @ 0x10476cca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 167_settings_manager (address-natural: after process_object_event_10476c66 0x10476c66)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_10476cca(int param_1)

{
  return *(uint *)(param_1 + 0xc) & 0xffff;
}
