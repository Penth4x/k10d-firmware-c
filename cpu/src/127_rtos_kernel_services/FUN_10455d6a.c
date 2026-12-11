/* @k10d FUN_10455d6a @ 0x10455d6a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10455d6a(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x144) = *(ushort *)(*param_1 + 0x144) & 0xff00 | param_2 & 0xff;
  return;
}
