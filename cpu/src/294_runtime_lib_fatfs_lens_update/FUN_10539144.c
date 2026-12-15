/* @k10d FUN_10539144 @ 0x10539144
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 104 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10539144(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 == 0) {
    if ((uint)*(ushort *)(param_1 + 0x22) + (uint)*(ushort *)(param_1 + 0x20) +
        (uint)*(ushort *)(param_1 + 0x24) + (uint)*(ushort *)(param_1 + 0x26) +
        (uint)*(ushort *)(param_1 + 0x28) + (uint)*(ushort *)(param_1 + 0x38) != 0) {
      return 0xfffffff0;
    }
  }
  else if (iVar1 == 1) {
    if ((uint)*(ushort *)(param_1 + 0x2c) + (uint)*(ushort *)(param_1 + 0x2e) != 0) {
      return 0xfffffff0;
    }
  }
  else if ((iVar1 == 2) &&
          ((uint)*(ushort *)(param_1 + 0x30) + (uint)*(ushort *)(param_1 + 0x32) +
           (uint)*(ushort *)(param_1 + 0x36) != 0)) {
    return 0xfffffff0;
  }
  return 0;
}
