/* @k10d FUN_1045493e @ 0x1045493e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_flag_bit_8_in_object_field 0x104548fe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045493e(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 4) = *(ushort *)(*param_1 + 4) & 0xff20 | param_2;
  return;
}
