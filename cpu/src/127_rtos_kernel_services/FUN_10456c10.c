/* @k10d FUN_10456c10 @ 0x10456c10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456c10(int *param_1,uint param_2)

{
  *(uint *)(*param_1 + 0x68) = param_2 & 0x3ffffff0;
  return;
}
