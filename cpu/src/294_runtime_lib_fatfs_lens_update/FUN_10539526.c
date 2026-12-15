/* @k10d FUN_10539526 @ 0x10539526
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 152 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10539526(int param_1,int *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 8);
  if ((iVar1 == 0) &&
     ((uint)*(ushort *)(param_1 + 0x22) + (uint)*(ushort *)(param_1 + 0x20) +
      (uint)*(ushort *)(param_1 + 0x24) != 0)) {
    return 0xfffffff0;
  }
  if ((*(int *)(param_1 + 0x10) == *param_2) && (*(int *)(param_1 + 0x14) == param_2[1])) {
    if (((*(byte *)(param_3 + 0x1f) & 0x10) != 0) && (iVar1 == 1)) {
      if ((uint)*(ushort *)(param_1 + 0x2c) + (uint)*(ushort *)(param_1 + 0x2e) +
          (uint)*(ushort *)(param_1 + 0x2a) != 0) {
        return 0xfffffe0a;
      }
      return 1;
    }
    if (((*(byte *)(param_3 + 0x1f) & 0x10) == 0) && (iVar1 == 2)) {
      if ((uint)*(ushort *)(param_1 + 0x30) + (uint)*(ushort *)(param_1 + 0x32) +
          (uint)*(ushort *)(param_1 + 0x36) + (uint)*(ushort *)(param_1 + 0x34) != 0) {
        return 0xfffffe0a;
      }
      return 1;
    }
  }
  return 0;
}
