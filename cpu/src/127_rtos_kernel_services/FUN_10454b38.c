/* @k10d FUN_10454b38 @ 0x10454b38
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454b38(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x106) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}
