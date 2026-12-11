/* @k10d FUN_10455106 @ 0x10455106
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10455106(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x16) = param_2 & 0xfe;
  return;
}
