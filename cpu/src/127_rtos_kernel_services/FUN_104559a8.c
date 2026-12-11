/* @k10d FUN_104559a8 @ 0x104559a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104559a8(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x6e) = param_2 & 0x1ffe;
  return;
}
