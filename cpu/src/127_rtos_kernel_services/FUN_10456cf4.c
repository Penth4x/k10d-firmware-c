/* @k10d FUN_10456cf4 @ 0x10456cf4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10456cc8 0x10456cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_10456cf4(int *param_1)

{
  return (*(ushort *)(*param_1 + 0x20) & 0xc000) == 0xc000;
}
