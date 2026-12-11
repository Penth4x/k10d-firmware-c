/* @k10d FUN_10454968 @ 0x10454968
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_flag_bit_8_in_object_field 0x104548fe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454968(int *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xffc0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x20;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}
