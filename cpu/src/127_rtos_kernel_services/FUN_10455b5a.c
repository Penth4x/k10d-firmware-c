/* @k10d FUN_10455b5a @ 0x10455b5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10455b5a(int *param_1,short param_2)

{
  *(ushort *)(*param_1 + 0x5e) = *(ushort *)(*param_1 + 0x5e) & 0xfe | param_2 << 8;
  return;
}
