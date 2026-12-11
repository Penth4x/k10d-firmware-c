/* @k10d FUN_10456bd6 @ 0x10456bd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456bd6(int *param_1,uint32_t *param_2,uint32_t param_3)

{
  *(uint32_t *)(*param_1 + 0x5c) = param_3;
  *(uint32_t *)(*param_1 + 0x60) = *param_2;
  *(uint32_t *)(*param_1 + 100) = param_2[1];
  return;
}
