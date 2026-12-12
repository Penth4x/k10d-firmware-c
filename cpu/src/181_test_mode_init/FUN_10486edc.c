/* @k10d FUN_10486edc @ 0x10486edc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 181_test_mode_init (address-natural: after dispatch_four_virtual_helpers 0x10486eb0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10486edc(int param_1)

{
  *(uint8_t *)(param_1 + 0x58) = 1;
  return;
}
