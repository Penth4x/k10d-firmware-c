/* @k10d FUN_10456b24 @ 0x10456b24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456b24(int *param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(*param_1 + 0x54) = (param_3 & 0x1e) << 8 | param_2 & 0x1e;
  return;
}
