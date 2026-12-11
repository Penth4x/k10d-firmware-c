/* @k10d FUN_10456b64 @ 0x10456b64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10456b64(int *param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(*param_1 + 0x56) = param_3 & 0xffe;
  *(ushort *)(*param_1 + 0x58) = param_2 & 0x1ffe;
  return;
}
