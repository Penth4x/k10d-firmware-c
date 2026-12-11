/* @k10d FUN_104559f2 @ 0x104559f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104559f2(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x12e) = param_2 & 0x1ffe;
  return;
}
