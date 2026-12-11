/* @k10d FUN_10456e96 @ 0x10456e96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456e96(int *param_1,uint param_2)

{
  *(uint *)(*param_1 + 0x2c) = param_2 & 0x3ffffff0;
  return;
}
