/* @k10d FUN_104e61f4 @ 0x104e61f4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_object_with_vtable_and_flag 0x104e61c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e61f4(int param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = 1;
    if (*(ushort *)(param_1 + 0x14) != param_2) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
