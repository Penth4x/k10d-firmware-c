/* @k10d loop_process_param_blocks @ 0x1053d1a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after dispatch_lens_fw_update_step_1053d138 0x1053d138)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_transfer_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
/* WARNING: Instruction at (ram,0x1053d1e6) overlaps instruction at (ram,0x1053d1e4)
    */

int loop_process_param_blocks(void *param_1,uint param_2)

{
  int iVar1;
  uint uStack_14;
  
  do {
    iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,param_2,1,&uStack_14);
    if (iVar1 != 0) {
      return iVar1;
    }
    clear_lens_update_entry(param_1,param_2);
    iVar1 = dispatch_lens_update_step((int)param_1,param_2,0);
    if (iVar1 != 0) {
      return iVar1;
    }
    if (uStack_14 < 2) {
      return 0;
    }
    param_2 = uStack_14;
  } while (uStack_14 <= *(uint *)((int)param_1 + 0x4c));
  return 0;
}
