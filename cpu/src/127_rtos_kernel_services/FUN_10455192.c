/* @k10d FUN_10455192 @ 0x10455192
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10455192(int *param_1,uint param_2,uint param_3,uint param_4,ushort param_5)

{
  *(ushort *)(*param_1 + 0x1a) = (ushort)(param_2 >> 1) & 0x1ff;
  *(ushort *)(*param_1 + 0x1c) = (ushort)(param_3 >> 1) & 0x1ff;
  *(ushort *)(*param_1 + 0x1e) = (ushort)(param_4 >> 1) & 0x1ff;
  *(ushort *)(*param_1 + 10) = param_5 >> 1 & 0x1ff;
  return;
}
