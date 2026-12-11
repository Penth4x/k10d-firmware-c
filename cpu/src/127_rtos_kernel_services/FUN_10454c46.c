/* @k10d FUN_10454c46 @ 0x10454c46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454c46(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0xd4) = param_2 & 0x7ff;
  return;
}
