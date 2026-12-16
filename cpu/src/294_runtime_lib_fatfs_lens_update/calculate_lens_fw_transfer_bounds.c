/* @k10d calculate_lens_fw_transfer_bounds @ 0x105431d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 280 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after transfer_buffer_in_chunks_10542f3e 0x10542f3e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int calculate_lens_fw_transfer_bounds(int param_1,int *param_2,uint32_t *param_3,int *param_4)

{
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  void *pvVar4;
  void *pvVar5;
  int iVar6;
  uintptr_t sp;
  int iStack_24;
  uint uStack_20;
  
  pvVar5 = (void *)param_3[1];
  uVar2 = *(uint *)(param_1 + 0x10);
  pvVar1 = (void *)(param_2[1] * uVar2);
  uVar3 = param_3[2];
  if (uVar3 == 0) {
    if (pvVar5 < pvVar1) {
      iStack_24 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(*param_2),(int)((void *)*param_3),(int)(pvVar5),(uint)(0),(int)&uStack_20);
      iVar6 = (int)pvVar5 - uStack_20;
      if (uStack_20 != 0) {
        uVar3 = ((uint)(uStack_20) / (uint)(uVar2));
        uVar2 = ((uint)(uStack_20) % (uint)(uVar2));
        if (uVar2 == 0) {
          uVar3 = uVar3 - 1;
        }
        *param_4 = *param_2 + uVar3;
      }
    }
    else {
      iStack_24 = compute_lens_fw_offset((void *)(param_1),(void *)(*param_3),(int *)(param_2),(uint *)(&uStack_20));
      iVar6 = (int)pvVar5 - uStack_20 * uVar2;
      if (iStack_24 < 0) {
        *param_4 = *param_2 + uStack_20;
      }
      else {
        *param_4 = *param_2 + param_2[1] + -1;
      }
    }
  }
  else {
    pvVar4 = pvVar5;
    if (pvVar1 <= (void *)(uVar3 + (int)pvVar5)) {
      pvVar4 = (void *)((int)pvVar1 - uVar3);
    }
    iStack_24 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(*param_2),(int)((void *)*param_3),(int)(pvVar4),(uint)(uVar3),(int)&uStack_20);
    iVar6 = (int)pvVar5 - uStack_20;
    if (iStack_24 < 0) {
      uVar2 = ((uint)(param_3[2] + uStack_20) / (uint)(uVar2));
      *param_4 = *param_2 + uVar2;
    }
    else {
      *param_4 = *param_2 + param_2[1] + -1;
    }
  }
  param_4[1] = param_3[1] - iVar6;
  return iStack_24;
}
