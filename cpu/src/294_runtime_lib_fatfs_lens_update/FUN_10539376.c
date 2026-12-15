/* @k10d FUN_10539376 @ 0x10539376
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 98 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10539376(int param_1,int *param_2)

{
  if (*(int *)(param_1 + 8) == 0) {
    if ((uint)*(ushort *)(param_1 + 0x22) + (uint)*(ushort *)(param_1 + 0x20) +
        (uint)*(ushort *)(param_1 + 0x24) != 0) {
      return 0xfffffff0;
    }
  }
  else if (((*(int *)(param_1 + 8) == 2) && (*(int *)(param_1 + 0x10) == *param_2)) &&
          (*(int *)(param_1 + 0x14) == param_2[1])) {
    if ((uint)*(ushort *)(param_1 + 0x30) + (uint)*(ushort *)(param_1 + 0x32) +
        (uint)*(ushort *)(param_1 + 0x36) + (uint)*(ushort *)(param_1 + 0x34) != 0) {
      return 0xfffffe0a;
    }
    return 1;
  }
  return 0;
}
