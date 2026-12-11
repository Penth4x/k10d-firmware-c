/* @k10d FUN_10455260 @ 0x10455260
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10455260(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x1e2) = *(ushort *)(*param_1 + 0x1e2) & 0x7e00 | param_2;
  return;
}
