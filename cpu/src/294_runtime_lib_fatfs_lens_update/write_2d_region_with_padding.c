/* @k10d write_2d_region_with_padding @ 0x10542b2c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes a 2D data region to a destination buffer, handling row alignment and padding.
 * summary:
 *   Calculates the destination offset based on row/column parameters and stride. It splits
 *   the write into aligned and unaligned segments, calling helper functions to transfer the
 *   data. It handles padding to align the end of the block and updates a progress or status
 *   pointer in the context structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int write_2d_region_with_padding(uint32_t param_1,int param_2,int param_3)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uintptr_t sp;
  uint *puVar7;
  int in_stack_00000010;
  uint32_t *in_stack_00000014;
  int *in_stack_00000018;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_30[8];
    uint uStack_28;
    int iStack_24;
    void* pvStack_20;
    uint uStack_1c;
    uint uStack_18;
    uint uStack_14;
    uint uStack_10;
    int iStack_c;
  } frame_;
  puVar7 = (uint *)frame_.auStack_30;
  frame_.uStack_10 = *(uint *)(in_stack_00000010 + 0xc);
  iVar3 = 0;
  iVar6 = *(int *)(in_stack_00000010 + 0x38) + (param_3 + -2) * *(int *)(in_stack_00000010 + 0x14);
  iVar4 = *(int *)(in_stack_00000010 + 0x38) + (param_2 + -2) * *(int *)(in_stack_00000010 + 0x14);
  uVar5 = in_stack_00000014[1];
  frame_.uStack_28 = in_stack_00000014[2];
  frame_.uStack_14 = unsigned_divide(frame_.uStack_28,frame_.uStack_10);
  frame_.uStack_1c = frame_.uStack_28 - frame_.uStack_14 * frame_.uStack_10;
  frame_.pvStack_20 = (void *)*in_stack_00000014;
  if (frame_.uStack_14 != 0) {
    iVar3 = FUN_1053e2b2((int)(in_stack_00000010), (int)(iVar6), (int)(iVar4), (int)(frame_.uStack_14));
    if (iVar3 < 0) {
      *in_stack_00000018 = 0;
      return iVar3;
    }
    iVar4 = iVar4 + frame_.uStack_14;
    iVar6 = iVar6 + frame_.uStack_14;
  }
  uVar2 = frame_.uStack_1c;
  pvVar1 = frame_.pvStack_20;
  if (frame_.uStack_1c != 0) {
    if (frame_.uStack_10 < frame_.uStack_1c + uVar5) {
      frame_.iStack_24 = frame_.uStack_10 - frame_.uStack_1c;
      *puVar7 = frame_.uStack_10 - frame_.uStack_1c;
      puVar7[1] = frame_.uStack_1c;
      iVar3 = write_two_buffer_blocks(in_stack_00000010,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
      if (iVar3 < 0) {
        *in_stack_00000018 = 0;
        return iVar3;
      }
      uVar5 = uVar5 - frame_.iStack_24;
      frame_.pvStack_20 = (void *)((int)frame_.pvStack_20 + frame_.iStack_24);
    }
    else {
      *puVar7 = uVar5;
      puVar7[1] = uVar2;
      iVar3 = write_two_buffer_blocks(in_stack_00000010,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
      if (iVar3 < 0) {
        *in_stack_00000018 = 0;
        return iVar3;
      }
      uVar5 = 0;
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 1;
  }
  uVar2 = unsigned_divide(uVar5,frame_.uStack_10);
  pvVar1 = frame_.pvStack_20;
  frame_.uStack_18 = uVar2;
  if (uVar2 != 0) {
    *puVar7 = (uint)&frame_.iStack_c;
    iVar3 = transfer_data_via_virtual_method(in_stack_00000010,iVar4,uVar2,(int)pvVar1,(int *)*puVar7);
    uVar5 = uVar5 - frame_.uStack_10 * frame_.iStack_c;
    if (iVar3 < 0) {
      *in_stack_00000018 = in_stack_00000014[1] - uVar5;
      return iVar3;
    }
    iVar4 = iVar4 + frame_.uStack_18;
    iVar6 = iVar6 + frame_.uStack_18;
    frame_.pvStack_20 = (void *)((int)frame_.pvStack_20 + frame_.uStack_10 * frame_.iStack_c);
  }
  pvVar1 = frame_.pvStack_20;
  if (uVar5 != 0) {
    *puVar7 = uVar5;
    puVar7[1] = 0;
    iVar3 = write_two_buffer_blocks(in_stack_00000010,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
    if (iVar3 < 0) {
      *in_stack_00000018 = in_stack_00000014[1] - uVar5;
      return iVar3;
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 1;
  }
  *in_stack_00000018 = in_stack_00000014[1];
  frame_.uStack_14 = unsigned_divide((*(int *)(in_stack_00000010 + 0x10) - in_stack_00000014[2]) -
                           in_stack_00000014[1],frame_.uStack_10);
  if (frame_.uStack_14 != 0) {
    iVar3 = FUN_1053e2b2((int)(in_stack_00000010), (int)(iVar6), (int)(iVar4), (int)(frame_.uStack_14));
  }
  return iVar3;
}
