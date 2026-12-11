/* @k10d FUN_104e62b2 @ 0x104e62b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 253_factory_screen_manager (address-natural: after free_heap_block_if_valid 0x104e6290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e62b2(int param_1,int param_2)

{
  if (*(int *)(param_1 + 0x1c) != 0) {
    *(int *)(param_2 + 0xc) = *(int *)(param_1 + 0x1c);
  }
  *(int *)(param_1 + 0x1c) = param_2;
  return;
}
