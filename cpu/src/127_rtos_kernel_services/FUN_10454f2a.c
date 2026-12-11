/* @k10d FUN_10454f2a @ 0x10454f2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454f2a(int *param_1,ushort param_2)

{
  *(ushort *)(*param_1 + 0x11a) = param_2 & 0x3fff;
  return;
}
