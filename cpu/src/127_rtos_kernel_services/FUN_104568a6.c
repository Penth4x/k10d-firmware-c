/* @k10d FUN_104568a6 @ 0x104568a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104568a6(int *param_1,short param_2)

{
  *(ushort *)(*param_1 + 0x40) = *(ushort *)(*param_1 + 0x40) & 0xfcfd | 0x800 | param_2 << 8;
  return;
}
