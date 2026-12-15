/* @k10d FUN_105395dc @ 0x105395dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 122 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_id_in_list 0x105390ea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_105395dc(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 == 0) {
    if ((uint)*(ushort *)(param_1 + 0x22) + (uint)*(ushort *)(param_1 + 0x20) != 0) {
      return 0xfffffff0;
    }
  }
  else if (iVar1 == 2) {
    if ((*(int *)(param_1 + 0x10) == *param_2) && (*(int *)(param_1 + 0x14) == param_2[1])) {
      if (*(short *)(param_1 + 0x36) != 0) {
        return 0xfffffe0a;
      }
      return 1;
    }
  }
  else if (((iVar1 == 1) && (*(int *)(param_1 + 0x10) == *param_2)) &&
          (*(int *)(param_1 + 0x14) == param_2[1])) {
    if (*(short *)(param_1 + 0x2e) != 0) {
      return 0xfffffe0a;
    }
    return 1;
  }
  return 0;
}
