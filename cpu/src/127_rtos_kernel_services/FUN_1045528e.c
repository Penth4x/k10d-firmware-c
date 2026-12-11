/* @k10d FUN_1045528e @ 0x1045528e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045528e(int *param_1,short param_2)

{
  *(ushort *)(*param_1 + 0x1e2) = *(ushort *)(*param_1 + 0x1e2) & 0xfe | param_2 << 8;
  return;
}
