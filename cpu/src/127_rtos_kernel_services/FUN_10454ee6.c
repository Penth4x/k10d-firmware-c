/* @k10d FUN_10454ee6 @ 0x10454ee6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454ee6(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x116) = param_2 & 0x3fff;
  return;
}
