/* @k10d write_2d_region_with_padding @ 0x10542b28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 486 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_data_in_blocks 0x105429e4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
int write_2d_region_with_padding(int param_1,int param_2,int param_3,uint32_t *param_4,int *param_5)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint *puVar7;
  /* stock frame offsets 0x48..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_48[2];
    uint uStack_40;
    int iStack_3c;
    void* pvStack_38;
    uint uStack_34;
    uint uStack_30;
    uint uStack_2c;
    uint uStack_28;
    int iStack_24;
  } frame_;
  puVar7 = (uint *)frame_.auStack_48;
  frame_.uStack_28 = *(uint *)(param_1 + 0xc);
  iVar3 = 0;
  iVar6 = *(int *)(param_1 + 0x38) + (param_3 + -2) * *(int *)(param_1 + 0x14);
  iVar4 = *(int *)(param_1 + 0x38) + (param_2 + -2) * *(int *)(param_1 + 0x14);
  uVar5 = param_4[1];
  frame_.uStack_40 = param_4[2];
  frame_.uStack_2c = unsigned_divide(frame_.uStack_40,frame_.uStack_28);
  frame_.uStack_34 = frame_.uStack_40 - frame_.uStack_2c * frame_.uStack_28;
  frame_.pvStack_38 = (void *)*param_4;
  if (frame_.uStack_2c != 0) {
    iVar3 = send_two_channel_block((int)(param_1), (int)(iVar6), (int)(iVar4), (int)(frame_.uStack_2c));
    if (iVar3 < 0) {
      *param_5 = 0;
      return iVar3;
    }
    iVar4 = iVar4 + frame_.uStack_2c;
    iVar6 = iVar6 + frame_.uStack_2c;
  }
  uVar2 = frame_.uStack_34;
  pvVar1 = frame_.pvStack_38;
  if (frame_.uStack_34 != 0) {
    if (frame_.uStack_28 < frame_.uStack_34 + uVar5) {
      frame_.iStack_3c = frame_.uStack_28 - frame_.uStack_34;
      *puVar7 = frame_.uStack_28 - frame_.uStack_34;
      puVar7[1] = frame_.uStack_34;
      iVar3 = write_two_buffer_blocks(param_1,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
      if (iVar3 < 0) {
        *param_5 = 0;
        return iVar3;
      }
      uVar5 = uVar5 - frame_.iStack_3c;
      frame_.pvStack_38 = (void *)((int)frame_.pvStack_38 + frame_.iStack_3c);
    }
    else {
      *puVar7 = uVar5;
      puVar7[1] = uVar2;
      iVar3 = write_two_buffer_blocks(param_1,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
      if (iVar3 < 0) {
        *param_5 = 0;
        return iVar3;
      }
      uVar5 = 0;
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 1;
  }
  uVar2 = unsigned_divide(uVar5,frame_.uStack_28);
  pvVar1 = frame_.pvStack_38;
  frame_.uStack_30 = uVar2;
  if (uVar2 != 0) {
    *puVar7 = (uint)&frame_.iStack_24;
    iVar3 = transfer_data_via_virtual_method(param_1,iVar4,uVar2,(int)pvVar1,(int *)*puVar7);
    uVar5 = uVar5 - frame_.uStack_28 * frame_.iStack_24;
    if (iVar3 < 0) {
      *param_5 = param_4[1] - uVar5;
      return iVar3;
    }
    iVar4 = iVar4 + frame_.uStack_30;
    iVar6 = iVar6 + frame_.uStack_30;
    frame_.pvStack_38 = (void *)((int)frame_.pvStack_38 + frame_.uStack_28 * frame_.iStack_24);
  }
  pvVar1 = frame_.pvStack_38;
  if (uVar5 != 0) {
    *puVar7 = uVar5;
    puVar7[1] = 0;
    iVar3 = write_two_buffer_blocks(param_1,iVar6,iVar4,pvVar1,*puVar7,puVar7[1]);
    if (iVar3 < 0) {
      *param_5 = param_4[1] - uVar5;
      return iVar3;
    }
    iVar4 = iVar4 + 1;
    iVar6 = iVar6 + 1;
  }
  *param_5 = param_4[1];
  frame_.uStack_2c = unsigned_divide((*(int *)(param_1 + 0x10) - param_4[2]) - param_4[1],frame_.uStack_28);
  if (frame_.uStack_2c != 0) {
    iVar3 = send_two_channel_block((int)(param_1), (int)(iVar6), (int)(iVar4), (int)(frame_.uStack_2c));
  }
  return iVar3;
}
