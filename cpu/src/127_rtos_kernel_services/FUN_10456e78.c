/* @k10d FUN_10456e78 @ 0x10456e78
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456e78(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x2a) = param_2 & 0x1ffc;
  return;
}
