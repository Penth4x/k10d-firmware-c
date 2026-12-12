/* @k10d FUN_104e062a @ 0x104e062a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 251_buffer_state_manager (address-natural: after FUN_104e0620 0x104e0620)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e062a(int param_1)

{
  if (*(int *)(param_1 + 0xc) == 2) {
    *(uint32_t *)(param_1 + 0x1010) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
  }
  return;
}
