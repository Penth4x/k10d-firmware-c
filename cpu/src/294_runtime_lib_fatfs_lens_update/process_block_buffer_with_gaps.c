/* @k10d process_block_buffer_with_gaps @ 0x1053cc46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 854 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after store_swapped_word_at_offset 0x1053cba4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
/* WARNING: Instruction at (ram,0x1053cdba) overlaps instruction at (ram,0x1053cdb8)
    */

int process_block_buffer_with_gaps(void *param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  void *pvVar3;
  uint32_t *puVar4;
  int iVar5;
  uint *puVar6;
  int *piVar7;
  uint uVar8;
  int *piVar9;
  /* stock frame offsets 0x68..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_68[1];
    int iStack_64;
    uint uStack_60;
    uint uStack_5c;
    uint uStack_58;
    uint uStack_54;
    int iStack_50;
    uint uStack_4c;
    int iStack_48;
    uint uStack_44;
    uint uStack_40;
    int iStack_3c;
    uint uStack_38;
    int* piStack_34;
    uint uStack_30;
    int iStack_2c;
    uint uStack_28;
    uint8_t auStack_24[4];
    uint8_t auStack_20[4];
    uint8_t tail_[4];
  } frame_;
  piVar9 = (int *)frame_.auStack_68;
  frame_.uStack_28 = (*(uint *)((int)param_1 + 0x50) | 0xff0000) >> 8 |
              *(uint *)((int)param_1 + 0x50) >> 0x18 |
              (*(uint *)((int)param_1 + 0x50) | 0xff00) << 8 | *(int *)((int)param_1 + 0x50) << 0x18
  ;
  frame_.iStack_2c = 0;
  frame_.uStack_30 = unsigned_divide(*(uint *)((int)param_1 + 0x4c),param_2[5]);
  uVar1 = compute_modulo_10544c28(*(uint *)((int)param_1 + 0x4c),param_2[5]);
  if (uVar1 != 0) {
    frame_.uStack_30 = frame_.uStack_30 + 1;
  }
  if (*param_2 == frame_.uStack_30) {
    frame_.piStack_34 = (int *)param_2[9];
    if (*(int *)((int)frame_.piStack_34 + 0xc) != 1) {
      *(uint32_t *)((int)frame_.piStack_34 + 0xc) = 1;
      param_2[1] = param_2[1] - *(int *)((int)frame_.piStack_34 + 4);
    }
    *(uint *)((int)frame_.piStack_34 + 4) = *param_2;
    puVar4 = *(uint32_t **)((int)frame_.piStack_34 + 8);
    *puVar4 = 0xffffffff;
    puVar4[1] = 0xffffffff;
    frame_.uStack_38 = *(uint *)((int)param_1 + 0x4c);
    uVar1 = 0;
    frame_.iStack_3c = 2;
    puVar6 = puVar4 + 2;
    frame_.iStack_64 = 2;
    for (frame_.uStack_40 = 2; frame_.iStack_64 = frame_.iStack_64 + 1, frame_.uStack_40 < frame_.uStack_38; frame_.uStack_40 = frame_.uStack_40 + 1)
    {
      if (*puVar6 == frame_.uStack_28) {
        frame_.iStack_2c = frame_.iStack_2c + 1;
        if (uVar1 != 0) {
          insert_lens_fw_block((int)param_2,frame_.iStack_3c,uVar1);
        }
        uVar1 = 0;
        frame_.iStack_3c = frame_.iStack_64;
      }
      else {
        uVar1 = uVar1 + 1;
        *puVar6 = 0;
      }
      puVar6 = puVar6 + 1;
    }
    if (uVar1 != 0) {
      insert_lens_fw_block((int)param_2,frame_.iStack_3c,uVar1);
    }
  }
  else {
    frame_.uStack_44 = 0;
    iVar2 = iterate_struct_array_entries(param_1,param_2);
    if (iVar2 != 0) {
      return iVar2;
    }
    piVar7 = (int *)param_2[9];
    uVar1 = *param_2;
    iVar5 = *(int *)((int)param_1 + 0x30);
    pvVar3 = (void *)piVar7[2];
    *piVar9 = (int)frame_.auStack_24;
    iVar2 = write_buffer_via_virtual_method(param_1,iVar5,uVar1,pvVar3,(int *)*piVar9);
    frame_.iStack_48 = iVar5;
    frame_.piStack_34 = piVar7;
    if (iVar2 != 0) {
      if (iVar2 == -6) {
        return -6;
      }
      return -0x385;
    }
    piVar7[1] = *param_2;
    puVar4 = (uint32_t *)piVar7[2];
    *puVar4 = 0xffffffff;
    puVar4[1] = 0xffffffff;
    puVar6 = puVar4 + 2;
    frame_.uStack_4c = param_2[5] * uVar1;
    frame_.iStack_50 = 2;
    frame_.uStack_54 = 2;
    frame_.uStack_58 = 2;
    uVar8 = 0;
    do {
      frame_.uStack_60 = frame_.uStack_58;
      if (*(uint *)((int)param_1 + 0x4c) < frame_.uStack_4c) {
        frame_.uStack_4c = *(uint *)((int)param_1 + 0x4c);
      }
      for (; frame_.uStack_60 = frame_.uStack_60 + 1, frame_.uStack_58 < frame_.uStack_4c; frame_.uStack_58 = frame_.uStack_58 + 1) {
        if (*puVar6 == frame_.uStack_28) {
          frame_.iStack_2c = frame_.iStack_2c + 1;
          if (uVar8 != 0) {
            insert_lens_fw_block((int)param_2,frame_.uStack_54,uVar8);
          }
          uVar8 = 0;
          frame_.uStack_54 = frame_.uStack_60;
        }
        else {
          uVar8 = uVar8 + 1;
          if (*puVar6 != 0) {
            *puVar6 = 0;
            frame_.iStack_50 = frame_.iStack_50 + 1;
          }
        }
        puVar6 = puVar6 + 1;
      }
      if (frame_.iStack_50 != 0) {
        for (frame_.uStack_5c = 0; frame_.uStack_5c < *(uint *)((int)param_1 + 0x24); frame_.uStack_5c = frame_.uStack_5c + 1) {
          iVar2 = frame_.iStack_48 + frame_.uStack_5c * *(int *)((int)param_1 + 0x3c);
          iVar5 = frame_.piStack_34[2];
          *piVar9 = (int)frame_.auStack_20;
          iVar2 = transfer_data_via_virtual_method((int)param_1,iVar2,uVar1,iVar5,(int *)*piVar9);
          if (iVar2 != 0) {
            if (iVar2 == -6) {
              return -6;
            }
            return -0x386;
          }
        }
        frame_.iStack_50 = 0;
      }
      iVar2 = frame_.iStack_48 + uVar1;
      frame_.uStack_44 = frame_.uStack_44 + uVar1;
      frame_.iStack_48 = iVar2;
      if ((frame_.uStack_30 - frame_.uStack_44 < uVar1) && (uVar1 = frame_.uStack_30 - frame_.uStack_44, uVar1 == 0)) break;
      pvVar3 = (void *)frame_.piStack_34[2];
      *piVar9 = (int)frame_.auStack_24;
      iVar2 = write_buffer_via_virtual_method(param_1,iVar2,uVar1,pvVar3,(int *)*piVar9);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x385;
      }
      *frame_.piStack_34 = frame_.iStack_48;
      puVar6 = (uint *)frame_.piStack_34[2];
      frame_.uStack_4c = param_2[5] * uVar1 + frame_.uStack_4c;
    } while (frame_.uStack_44 < frame_.uStack_30);
    if (uVar8 != 0) {
      insert_lens_fw_block((int)param_2,frame_.uStack_54,uVar8);
    }
    if (*frame_.piStack_34 != *(int *)((int)param_1 + 0x30)) {
      *frame_.piStack_34 = *(int *)((int)param_1 + 0x30);
      iVar2 = *(int *)((int)param_1 + 0x30);
      uVar1 = *param_2;
      pvVar3 = (void *)frame_.piStack_34[2];
      *piVar9 = (int)frame_.auStack_24;
      iVar2 = write_buffer_via_virtual_method(param_1,iVar2,uVar1,pvVar3,(int *)*piVar9);
      if (iVar2 != 0) {
        if (iVar2 == -6) {
          return -6;
        }
        return -0x385;
      }
    }
  }
  uVar1 = (*(int *)((int)param_1 + 0x4c) - frame_.iStack_2c) - 2;
  param_2[6] = uVar1;
  param_2[8] = uVar1;
  *(int *)((int)param_1 + 0x74) = frame_.iStack_2c;
  return 0;
}
