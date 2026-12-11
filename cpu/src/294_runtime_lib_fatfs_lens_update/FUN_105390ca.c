/* @k10d FUN_105390ca @ 0x105390ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_entry_present 0x10539084)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105390ca(int param_1,short *param_2)

{
  int iVar1;
  
  *param_2 = 0;
  for (iVar1 = *(int *)(*(int *)(param_1 + 100) + 0x14); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    *param_2 = *param_2 + 1;
  }
  return 0;
}
