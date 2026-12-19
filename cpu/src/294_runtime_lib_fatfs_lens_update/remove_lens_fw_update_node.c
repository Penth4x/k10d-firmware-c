/* @k10d remove_lens_fw_update_node @ 0x10538c98
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 128 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after get_lens_fw_update_offset 0x10538c72)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int remove_lens_fw_update_node(uint32_t param_1)

{
  int iVar1;
  uintptr_t sp;
  int *piStack_10;
  
  iVar1 = check_lens_fw_id_in_list(param_1, (int *)&piStack_10);
  if (iVar1 == 0) {
    iVar1 = *(int *)(*(int *)(piStack_10[2] + 0xc) + 100);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + -1;
    if (*(int **)(iVar1 + 0x14) == piStack_10) {
      *(int *)(iVar1 + 0x14) = piStack_10[1];
    }
    if (*(int **)(iVar1 + 0x18) == piStack_10) {
      *(int *)(iVar1 + 0x18) = *piStack_10;
    }
    if (*piStack_10 != 0) {
      *(int *)(*piStack_10 + 4) = piStack_10[1];
    }
    if ((int *)piStack_10[1] != (int *)0x0) {
      *(int *)piStack_10[1] = *piStack_10;
    }
    release_lens_update_context_1053905e(piStack_10);
    iVar1 = 0;
  }
  return iVar1;
}
