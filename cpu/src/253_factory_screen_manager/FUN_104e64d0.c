/* @k10d FUN_104e64d0 @ 0x104e64d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_string_to_struct_offset 0x104e64a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e64d0(int param_1,uint32_t param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x24) = param_2;
  *(uint32_t *)(param_1 + 0x1c) = param_3;
  *(uint32_t *)(param_1 + 0x20) = param_3;
  *(uint32_t *)(param_1 + 0x2ec) = param_3;
  return 1;
}
