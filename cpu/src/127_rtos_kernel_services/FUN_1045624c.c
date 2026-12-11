/* @k10d FUN_1045624c @ 0x1045624c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045624c(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x10c) = *(ushort *)(*param_1 + 0x10c) & 0x1ffe | param_2;
  return;
}
