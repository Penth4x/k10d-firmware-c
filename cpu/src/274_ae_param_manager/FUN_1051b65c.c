/* @k10d FUN_1051b65c @ 0x1051b65c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 274_ae_param_manager (address-natural: after read_byte_at_offset_0x20_1051b650 0x1051b650)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1051b65c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  return;
}
