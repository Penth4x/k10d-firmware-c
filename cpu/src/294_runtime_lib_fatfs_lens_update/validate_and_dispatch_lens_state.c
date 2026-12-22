/* @k10d validate_and_dispatch_lens_state @ 0x10543a44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 166 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_ascii_char 0x10543a20)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
#include "sdfs_node_pool.h"
int validate_and_dispatch_lens_state(uint32_t param_1)

{
  uint16_t uVar1;
  int iVar2;
  void *pvVar3;
  int *piVar4;
  int *piStack_1c;
  
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&piStack_1c));
  if (iVar2 == 0) {
    if (*(int *)(*piStack_1c + 8) == 2) {
      pvVar3 = *(void **)(*piStack_1c + 0xc);
      if (*(short *)(*(int *)((int)pvVar3 + 100) + 0xe) == 0) {
        if (((*(short *)((int)piStack_1c + 6) == 0) || (piStack_1c[2] != 0)) ||
           ((iVar2 = lens_fw_update_step_1053db22((int)(pvVar3)), iVar2 == 0 &&
            (iVar2 = validate_and_swap_block_fields((void *)(pvVar3),(int *)(*piStack_1c + 0x10),(void *)(piStack_1c)), iVar2 == 0)))) {
          piVar4 = (int *)*piStack_1c;
          uVar1 = *(uint16_t *)(piStack_1c + 1);
          iVar2 = sdfs_node_pool_remove((uint32_t)(param_1));
          if (iVar2 == 0) {
            iVar2 = decrement_lens_update_step((uint16_t)(uVar1),(int *)(piVar4));
          }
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
