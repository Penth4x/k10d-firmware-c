/* @k10d FUN_104e0608 @ 0x104e0608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bca70_delete 0x104e05b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e0608(int param_1)

{
  *(uint32_t *)(param_1 + 0x1010) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x1024) = 0;
  return 1;
}
