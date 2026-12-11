/* @k10d FUN_104567be @ 0x104567be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104567be(int *param_1,int param_2,int param_3)

{
  uint16_t uStack_a;
  
  uStack_a = 0;
  if (param_2 != 0) {
    uStack_a = 0x4000;
  }
  if (param_3 != 0) {
    uStack_a = uStack_a | 0x1000;
  }
  *(ushort *)(*param_1 + 0x40) = *(ushort *)(*param_1 + 0x40) & 0xfff | uStack_a | 0x800;
  return;
}
