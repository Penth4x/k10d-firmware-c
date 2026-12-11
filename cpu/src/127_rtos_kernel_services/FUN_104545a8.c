/* @k10d FUN_104545a8 @ 0x104545a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104545a8(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 2) = *(ushort *)(*param_1 + 2) & 0x3fff | param_2;
  return;
}
