/* @k10d transfer_buffer_in_chunks_10542f3a @ 0x10542f3a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 280 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after compute_lens_fw_offset 0x10542eec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10543050) overlaps instruction at (ram,0x1054304e)
    */

int transfer_buffer_in_chunks_10542f3a(int param_1,uint *param_2,uint32_t *param_3,int *param_4)

{
  int iVar1;
  uint uVar2;
  void *pvVar3;
  void *pvVar4;
  int iVar5;
  void *pvVar6;
  uintptr_t sp;
  uint *puVar7;
  /* stock frame offsets 0x40..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_40[2];
    uint uStack_38;
    int iStack_34;
    uint uStack_30;
    void* pvStack_2c;
    uint uStack_28;
  } frame_;
  puVar7 = (uint *)frame_.auStack_40;
  frame_.iStack_34 = param_3[2];
  iVar5 = 0;
  pvVar4 = (void *)param_3[1];
  pvVar6 = (void *)*param_3;
  frame_.uStack_30 = *(uint *)(param_1 + 0x10);
  frame_.uStack_38 = (uint)(frame_.iStack_34 + (int)pvVar4) / (uint)frame_.uStack_30;
  uVar2 = (uint)(frame_.iStack_34 + (int)pvVar4) % (uint)frame_.uStack_30;
  if (uVar2 != 0) {
    frame_.uStack_38 = frame_.uStack_38 + 1;
  }
  if ((param_2[1] == 0) || (param_2[2] == 0)) {
    iVar5 = dispatch_lens_fw_update((int)(param_1),(int)(frame_.uStack_38),(void *)(param_2));
    if (iVar5 < 0) goto code_r0x105431bc;
  }
  else if (frame_.uStack_38 < param_2[1]) {
    param_2[1] = frame_.uStack_38;
    param_2[2] = *param_2 + frame_.uStack_38;
  }
  frame_.pvStack_2c = (void *)(param_2[1] * frame_.uStack_30);
  if (frame_.iStack_34 != 0) {
    pvVar3 = pvVar4;
    if (frame_.pvStack_2c <= (void *)(frame_.iStack_34 + (int)pvVar4)) {
      pvVar3 = (void *)((int)frame_.pvStack_2c - frame_.iStack_34);
    }
    uVar2 = *param_2;
    *puVar7 = frame_.iStack_34;
    puVar7[1] = (uint)&frame_.uStack_28;
    iVar5 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(uVar2),(int)(pvVar6),(int)(pvVar3),(uint)(*puVar7),(int)(puVar7[1]));
    pvVar4 = (void *)((int)pvVar4 - frame_.uStack_28);
    pvVar6 = (void *)((int)pvVar6 + frame_.uStack_28);
    if (iVar5 < 0) {
      uVar2 = ((uint)(frame_.iStack_34 + frame_.uStack_28) / (uint)(frame_.uStack_30));
      *param_4 = *param_2 + uVar2;
      goto code_r0x105431bc;
    }
    iVar1 = *param_2 + param_2[1] + -1;
    if (pvVar4 == 0) {
      *param_4 = iVar1;
      goto code_r0x105431bc;
    }
    *param_4 = iVar1;
    frame_.uStack_38 = frame_.uStack_38 - param_2[1];
    if ((param_2[2] < 2) || (*(uint *)(param_1 + 0x4c) < param_2[2])) {
      if (*(uint *)(param_1 + 0x50) < param_2[2]) {
        iVar5 = -0x1f5;
      }
      else {
        iVar5 = -0x390;
      }
      goto code_r0x105431bc;
    }
    *param_2 = param_2[2];
    iVar5 = dispatch_lens_fw_update((int)(param_1),(int)(frame_.uStack_38),(void *)(param_2));
    if (iVar5 < 0) goto code_r0x105431bc;
    frame_.pvStack_2c = (void *)(param_2[1] * frame_.uStack_30);
  }
  while (pvVar4 != 0) {
    if (pvVar4 < frame_.pvStack_2c) {
      uVar2 = *param_2;
      *puVar7 = 0;
      puVar7[1] = (uint)&frame_.uStack_28;
      iVar5 = compute_lens_fw_block_offset_10542e98((int)(param_1),(int)(uVar2),(int)(pvVar6),(int)(pvVar4),(uint)(*puVar7),(int)(puVar7[1]));
      pvVar4 = (void *)((int)pvVar4 - frame_.uStack_28);
      pvVar6 = (void *)((int)pvVar6 + frame_.uStack_28);
      if (frame_.uStack_28 != 0) {
        frame_.pvStack_2c = (void *)((uint)(frame_.uStack_28) / (uint)(frame_.uStack_30));
        uVar2 = ((uint)(frame_.uStack_28) % (uint)(frame_.uStack_30));
        if (uVar2 == 0) {
          frame_.pvStack_2c = (void *)((int)frame_.pvStack_2c - 1);
        }
        *param_4 = *param_2 + (int)frame_.pvStack_2c;
      }
      if ((iVar5 < 0) || (pvVar4 != 0)) break;
    }
    else {
      iVar5 = compute_lens_fw_offset((void *)(param_1),(void *)(pvVar6),(int *)(param_2),(uint *)(&frame_.uStack_28));
      pvVar4 = (void *)((int)pvVar4 - frame_.uStack_28 * frame_.uStack_30);
      pvVar6 = (void *)((int)pvVar6 + frame_.uStack_28 * frame_.uStack_30);
      if (iVar5 < 0) {
        *param_4 = *param_2 + frame_.uStack_28;
        break;
      }
      *param_4 = *param_2 + param_2[1] + -1;
      frame_.uStack_38 = frame_.uStack_38 - param_2[1];
      if (pvVar4 != 0) {
        uVar2 = param_2[2];
        if ((uVar2 < 2) || (*(uint *)(param_1 + 0x4c) < uVar2)) {
          if (*(uint *)(param_1 + 0x50) < param_2[2]) {
            iVar5 = -0x1f5;
          }
          else {
            iVar5 = -0x390;
          }
          break;
        }
        *param_2 = uVar2;
        iVar5 = dispatch_lens_fw_update((int)(param_1),(int)(frame_.uStack_38),(void *)(param_2));
        if (iVar5 != 0) break;
        frame_.pvStack_2c = (void *)(param_2[1] * frame_.uStack_30);
      }
    }
  }
code_r0x105431bc:
  param_4[1] = param_3[1] - (int)pvVar4;
  return iVar5;
}
