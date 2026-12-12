/* @k10d FUN_1051b662 @ 0x1051b662
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after read_byte_at_offset_0x20_1051b650 0x1051b650)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1051b662(int param_1)

{
  return *(uint32_t *)(param_1 + 0x24);
}
