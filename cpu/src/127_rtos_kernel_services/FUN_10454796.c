/* @k10d FUN_10454796 @ 0x10454796
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454796(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 4) = *(ushort *)(*param_1 + 4) & 0x3fe0 | param_2;
  return;
}
