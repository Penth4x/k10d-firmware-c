/* @k10d check_lens_fw_update_ready @ 0x10543aea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_and_dispatch_lens_state 0x10543a46)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_node_pool.h"
int check_lens_fw_update_ready(uint32_t param_1)

{
  uint16_t uVar1;
  int iVar2;
  int *piVar3;
  uint32_t *puStack_18;
  
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&puStack_18));
  if (iVar2 == 0) {
    piVar3 = (int *)*puStack_18;
    if (piVar3[2] == 1) {
      if (*(short *)(*(int *)(piVar3[3] + 100) + 0xe) == 0) {
        uVar1 = *(uint16_t *)(puStack_18 + 1);
        iVar2 = sdfs_node_pool_remove((uint32_t)(param_1));
        if (iVar2 == 0) {
          iVar2 = decrement_lens_update_step(uVar1,piVar3);
        }
      }
      else {
        iVar2 = -6;
      }
    }
    else {
      iVar2 = -9;
    }
  }
  return iVar2;
}
