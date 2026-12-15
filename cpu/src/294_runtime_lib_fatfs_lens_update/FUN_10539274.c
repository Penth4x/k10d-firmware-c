/* @k10d FUN_10539274 @ 0x10539274
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10539274(int param_1)

{
  uint32_t uVar1;
  
  if ((*(int *)(param_1 + 8) == 0) &&
     ((uint)*(ushort *)(param_1 + 0x22) + (uint)*(ushort *)(param_1 + 0x20) +
      (uint)*(ushort *)(param_1 + 0x24) + (uint)*(ushort *)(param_1 + 0x26) +
      (uint)*(ushort *)(param_1 + 0x28) != 0)) {
    uVar1 = 0xfffffff0;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
