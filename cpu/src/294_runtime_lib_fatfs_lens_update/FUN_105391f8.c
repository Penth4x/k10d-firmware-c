/* @k10d FUN_105391f8 @ 0x105391f8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105391f8(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 == 0) {
    if ((uint)*(ushort *)(param_1 + 0x22) + (uint)*(ushort *)(param_1 + 0x20) +
        (uint)*(ushort *)(param_1 + 0x24) + (uint)*(ushort *)(param_1 + 0x26) +
        (uint)*(ushort *)(param_1 + 0x28) != 0) {
      return 0xfffffff0;
    }
  }
  else if (iVar1 == 1) {
    if (*(short *)(param_1 + 0x2e) != 0) {
      return 0xfffffe0a;
    }
  }
  else if ((iVar1 == 2) && (*(short *)(param_1 + 0x36) != 0)) {
    return 0xfffffe0a;
  }
  return 0;
}
