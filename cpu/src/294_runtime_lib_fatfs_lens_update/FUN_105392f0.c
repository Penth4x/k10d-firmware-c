/* @k10d FUN_105392f0 @ 0x105392f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105392f0(int param_1,int *param_2)

{
  uint32_t uVar1;
  
  if (((*(int *)(param_1 + 8) == 1) && (*(int *)(param_1 + 0x10) == *param_2)) &&
     (*(int *)(param_1 + 0x14) == param_2[1])) {
    if (*(short *)(param_1 + 0x2e) == 0) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0xfffffe0a;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
