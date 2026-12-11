/* @k10d FUN_104554c6 @ 0x104554c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104554c6(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x38) = param_2 & 0xffe;
  return;
}
