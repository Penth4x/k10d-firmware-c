/* @k10d copy_virtual_result_to_buffer_1048ebce @ 0x1048ebce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after call_helper_if_field4_set 0x1048ebbe)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Type propagation algorithm not settling */

void copy_virtual_result_to_buffer_1048ebce(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  uint32_t auStack_20 [5];
  
  iVar1 = *(int *)(*(int *)(param_2 + 0x28) + 0x20);
  (((vtbl_entry*)(iVar1))[3].fn)
            (auStack_20 + 1,*(int *)(param_2 + 0x28) + (int)((vtbl_entry*)(iVar1))[3].adj);
  iVar1 = 0x10;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((int)auStack_20 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}
