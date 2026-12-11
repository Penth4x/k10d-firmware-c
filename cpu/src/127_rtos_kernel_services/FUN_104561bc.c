/* @k10d FUN_104561bc @ 0x104561bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104561bc(int *param_1,short param_2)

{
  *(ushort *)(*param_1 + 0x58) = *(ushort *)(*param_1 + 0x58) & 0xcf | param_2 << 4;
  return;
}
