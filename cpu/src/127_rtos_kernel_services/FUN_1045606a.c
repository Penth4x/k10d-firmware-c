/* @k10d FUN_1045606a @ 0x1045606a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045606a(int *param_1)

{
  return *(uint32_t *)(*param_1 + 0x184);
}
