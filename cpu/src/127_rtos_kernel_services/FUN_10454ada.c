/* @k10d FUN_10454ada @ 0x10454ada
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454ada(int *param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(*param_1 + 0xe) = *(ushort *)(*param_1 + 0xe) & 0x3d3d & (param_2 ^ 0xffff) | param_3;
  return;
}
