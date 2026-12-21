/* @k10d write_data_to_connected_device @ 0x10541a56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 1890 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_data_block_to_device 0x1054150a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_node_pool.h"
#include "sdfs_driver.h"
/* WARNING: Instruction at (ram,0x10541c1c) overlaps instruction at (ram,0x10541c1a)
    */

int write_data_to_connected_device(uint32_t param_1,void *param_2,uint param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  void *pvVar7;
  uint uVar8;
  int *piVar9;
  /* stock frame offsets 0xc0..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_c0[3];
    void* pvStack_b4;
    uint uStack_b0;
    uint uStack_ac;
    uint uStack_a8;
    uint uStack_a4;
    int iStack_a0;
    int iStack_9c;
    int iStack_98;
    uint8_t pad_0_[2];
    ushort uStack_92;
    uint8_t pad_1_[2];
    short sStack_8e;
    uint8_t pad_2_[2];
    short sStack_8a;
    uint8_t pad_3_[12];
    int iStack_7c;
    uint uStack_78;
    uint uStack_74;
    uint uStack_70;
    uint uStack_6c;
    uint8_t pad_4_[4];
    int iStack_64;
    uint uStack_60;
    uint uStack_5c;
    uint uStack_58;
    int* piStack_54;
    uint uStack_50;
    uint uStack_4c;
    uint uStack_48;
    uint uStack_44;
    int iStack_40;
    uint uStack_3c;
    int iStack_38;
    uint uStack_34;
    uint uStack_30;
    int iStack_2c;
    uint uStack_28;
    uint8_t pad_5_[28];
    uint uStack_8;
  } frame_;
  piVar9 = (int *)frame_.auStack_c0;
  frame_.iStack_64 = 0;
  if ((param_2 == 0) || (param_4 == (int *)0x0)) {
    return -0x16;
  }
  *param_4 = 0;
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&frame_.piStack_54));
  if (iVar2 != 0) {
    return iVar2;
  }
  frame_.iStack_7c = *frame_.piStack_54;
  if (*(int *)(frame_.iStack_7c + 8) != 2) {
    return -9;
  }
  if (*(short *)((int)frame_.piStack_54 + 6) == 0) {
    return -0x1e;
  }
  pvVar7 = *(void **)(frame_.iStack_7c + 0xc);
  if (*(short *)(*(int *)((int)pvVar7 + 100) + 0xe) != 0) {
    return -6;
  }
  *(uint32_t *)((int)pvVar7 + 0x78) = 0;
  frame_.uStack_58 = frame_.piStack_54[4];
  uVar8 = *(uint *)((int)pvVar7 + 0x10);
  if ((*(ushort *)((int)frame_.piStack_54 + 6) & 8) != 0) {
    frame_.piStack_54[7] = frame_.uStack_58;
    frame_.piStack_54[8] = frame_.piStack_54[6];
  }
  frame_.uStack_5c = frame_.piStack_54[7];
  if (frame_.uStack_58 < frame_.uStack_5c) {
    iVar2 = frame_.uStack_5c - frame_.uStack_58;
    frame_.uStack_4c = frame_.piStack_54[6];
    uVar3 = compute_modulo_10544c28(frame_.uStack_58,uVar8);
    iVar2 = transfer_buffer_block((void *)(pvVar7), (uint)(uVar3), (uint)(iVar2), (uint *)(&frame_.uStack_a8), (uint *)(&frame_.uStack_4c));
    frame_.uStack_74 = frame_.piStack_54[5];
    if (frame_.uStack_74 == 0) {
      frame_.piStack_54[5] = frame_.uStack_4c;
    }
    else {
      frame_.uStack_78 = frame_.piStack_54[6];
      if (frame_.uStack_78 != frame_.uStack_4c) {
        if (frame_.uStack_74 == frame_.uStack_78) {
          frame_.piStack_54[5] = frame_.uStack_4c;
        }
        else {
          uVar3 = unsigned_divide(frame_.uStack_58 - 1,uVar8);
          iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar7,frame_.uStack_74,uVar3 - 1,&frame_.uStack_44);
          if (iVar1 != 0) {
            return iVar1;
          }
          iVar1 = dispatch_lens_update_step((int)pvVar7,frame_.uStack_44,frame_.uStack_4c);
          if (iVar1 != 0) {
            return iVar1;
          }
        }
      }
    }
    frame_.piStack_54[2] = 0;
    frame_.piStack_54[6] = frame_.uStack_a8;
    frame_.piStack_54[8] = frame_.uStack_a8;
    frame_.uStack_58 = frame_.piStack_54[4] + frame_.uStack_a4;
    frame_.piStack_54[4] = frame_.uStack_58;
    if (iVar2 != 0) {
      return iVar2;
    }
  }
  if (param_3 == 0) {
    return 0;
  }
  uVar3 = -frame_.uStack_5c - 1;
  frame_.uStack_8 = param_3;
  if ((uVar3 < param_3) && (frame_.uStack_8 = uVar3, uVar3 == 0)) {
    return -0x1b;
  }
  frame_.uStack_b0 = frame_.uStack_8;
  frame_.pvStack_b4 = param_2;
  frame_.uStack_ac = compute_modulo_10544c28(frame_.uStack_5c,uVar8);
  uVar6 = frame_.uStack_8 + frame_.uStack_ac;
  frame_.uStack_60 = frame_.uStack_ac;
  uVar4 = unsigned_divide(uVar6,uVar8);
  uVar5 = compute_modulo_10544c28(uVar6,uVar8);
  uVar3 = uVar4 + 1;
  if (uVar5 == 0) {
    uVar3 = uVar4;
  }
  frame_.uStack_6c = uVar6;
  iVar2 = FUN_1053db52((int)(pvVar7), (uint32_t *)(&frame_.iStack_40));
  if (iVar2 == 0) {
    if (frame_.iStack_40 == 0) {
      iVar2 = -0x1c;
    }
    else if (frame_.piStack_54[5] == 0) {
      frame_.uStack_4c = 0;
      *piVar9 = (int)&frame_.uStack_4c;
      piVar9[1] = 0;
      iVar2 = send_data_chunk_with_retry(pvVar7,uVar3,(int *)&frame_.pvStack_b4,(int *)&frame_.uStack_a8,(int *)*piVar9,
                           *(byte *)((int)piVar9 + 7));
      frame_.uStack_b0 = frame_.uStack_b0 - frame_.uStack_a4;
      frame_.piStack_54[5] = frame_.uStack_4c;
      if ((frame_.uStack_4c != 0) && (iVar2 == -0x1c)) {
        iVar2 = 0;
      }
    }
    else {
      frame_.uStack_50 = frame_.piStack_54[8];
      frame_.uStack_a8 = 0;
      frame_.uStack_a4 = 0;
      frame_.uStack_48 = frame_.uStack_50;
      if (((frame_.uStack_5c < uVar8) || (frame_.uStack_60 != 0)) || ((uVar3 == 1 && (frame_.uStack_5c != frame_.uStack_58)))) {
        if ((((frame_.piStack_54[2] == 0) && (frame_.uStack_5c != frame_.uStack_58)) &&
            (iVar2 = try_primary_then_fallback_loader(pvVar7), iVar2 != 0)) ||
           (((frame_.uStack_60 == 0 && (frame_.uStack_5c != 0)) &&
            (iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar7,frame_.uStack_50,1,&frame_.uStack_50), iVar2 != 0))))
        goto LAB_10542112;
        if (uVar8 < frame_.uStack_6c) {
          frame_.uStack_b0 = uVar8 - frame_.uStack_60;
        }
        iVar2 = write_data_in_blocks((int)(pvVar7), (int)(frame_.uStack_50), (uint32_t *)(&frame_.pvStack_b4), (int *)(&frame_.uStack_3c));
        if (iVar2 < 0) {
          if (iVar2 != -5) {
            frame_.uStack_b0 = frame_.uStack_8 - frame_.uStack_3c;
            goto LAB_10542112;
          }
          iVar2 = lens_fw_get_block_ptr(pvVar7,frame_.uStack_50,&frame_.iStack_38);
          if (iVar2 != 0) {
            iVar2 = -0x389;
            frame_.uStack_b0 = frame_.uStack_8;
            goto LAB_10542112;
          }
          memcpy_bytes((void *)(frame_.iStack_38 + 8 + frame_.uStack_60),frame_.pvStack_b4,frame_.uStack_b0);
          iVar2 = transmit_data_block_with_retry(pvVar7,frame_.iStack_38 + 8,frame_.uStack_50,(int *)&frame_.uStack_34);
          clear_lens_update_entry(pvVar7,frame_.uStack_50);
          if (iVar2 != 0) {
            frame_.uStack_b0 = frame_.uStack_8;
            goto LAB_10542112;
          }
          frame_.uStack_3c = frame_.uStack_b0;
          frame_.uStack_50 = frame_.uStack_34;
          if (frame_.uStack_5c < uVar8) {
            frame_.piStack_54[5] = frame_.uStack_34;
          }
          else {
            if (frame_.uStack_60 != 0) {
              uVar4 = unsigned_divide(frame_.uStack_5c - 1,uVar8);
              iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar7,frame_.piStack_54[5],uVar4 - 1,&frame_.uStack_48);
              if (iVar2 != 0) {
                frame_.uStack_b0 = frame_.uStack_8;
                goto LAB_10542112;
              }
            }
            iVar2 = dispatch_lens_update_step((int)pvVar7,frame_.uStack_48,frame_.uStack_34);
            if (iVar2 != 0) {
              frame_.uStack_b0 = frame_.uStack_8;
              goto LAB_10542112;
            }
          }
          if (frame_.piStack_54[6] == (int)frame_.uStack_50) {
            frame_.piStack_54[6] = frame_.uStack_34;
          }
        }
        frame_.uStack_b0 = frame_.uStack_8 - frame_.uStack_3c;
        frame_.pvStack_b4 = (void *)((int)frame_.pvStack_b4 + frame_.uStack_3c);
        uVar3 = uVar3 - 1;
        frame_.uStack_ac = 0;
        if (uVar3 != 0) {
          frame_.uStack_48 = frame_.uStack_50;
        }
        frame_.uStack_a8 = frame_.uStack_50;
        frame_.uStack_a4 = frame_.uStack_3c;
      }
      if ((uVar3 != 0) && (iVar2 = FUN_1053db52((int)(pvVar7), (uint32_t *)(&frame_.uStack_30)), iVar2 == 0)) {
        if (frame_.uStack_30 == 0) {
          iVar2 = -0x1c;
        }
        else {
          if ((frame_.uStack_30 < uVar3) && (uVar3 = frame_.uStack_30, frame_.uStack_30 * uVar8 < frame_.uStack_b0)) {
            frame_.iStack_64 = frame_.uStack_b0 - frame_.uStack_30 * uVar8;
            frame_.uStack_b0 = frame_.uStack_b0 - frame_.iStack_64;
          }
          if (frame_.uStack_58 < frame_.uStack_5c + frame_.uStack_a4 + frame_.uStack_b0) {
            *piVar9 = (int)&frame_.uStack_4c;
            piVar9[1] = 0;
            iVar2 = send_data_chunk_with_retry(pvVar7,uVar3,(int *)&frame_.pvStack_b4,(int *)&frame_.uStack_a8,(int *)*piVar9,
                                 *(byte *)((int)piVar9 + 7));
            if (iVar2 < 0) {
              if (frame_.uStack_4c != 0) {
                dispatch_lens_fw_update_step_1053d138(pvVar7,frame_.uStack_4c,*(uint32_t *)((int)pvVar7 + 0x54),0);
              }
              frame_.uStack_a8 = frame_.uStack_48;
            }
            else {
              frame_.uStack_b0 = frame_.uStack_b0 - frame_.uStack_a4;
              iVar2 = dispatch_lens_fw_update_step_1053d138(pvVar7,frame_.uStack_48,*(uint32_t *)((int)pvVar7 + 0x54),frame_.uStack_4c);
            }
          }
          else {
            iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar7,frame_.uStack_48,1,&frame_.uStack_50);
            uVar4 = frame_.uStack_48;
            uVar8 = frame_.uStack_50;
            if (iVar2 == 0) {
              if (uVar3 == 1) {
                iVar2 = write_data_in_blocks((int)(pvVar7), (int)(frame_.uStack_50), (uint32_t *)(&frame_.pvStack_b4), (int *)(&frame_.uStack_a4));
                if (iVar2 == -5) {
                  iVar2 = lens_fw_get_block_ptr(pvVar7,frame_.uStack_50,&frame_.iStack_2c);
                  if (iVar2 != 0) {
                    iVar2 = -0x389;
                    goto LAB_10542112;
                  }
                  memcpy_bytes((void *)(frame_.iStack_2c + 8),frame_.pvStack_b4,frame_.uStack_b0);
                  iVar2 = transmit_data_block_with_retry(pvVar7,frame_.iStack_2c + 8,frame_.uStack_50,(int *)&frame_.uStack_28);
                  clear_lens_update_entry(pvVar7,frame_.uStack_50);
                  if ((iVar2 != 0) ||
                     (iVar2 = dispatch_lens_update_step((int)pvVar7,frame_.uStack_48,frame_.uStack_28), iVar2 != 0))
                  goto LAB_10542112;
                  if (frame_.piStack_54[6] == (int)frame_.uStack_50) {
                    frame_.piStack_54[6] = frame_.uStack_28;
                  }
                  frame_.uStack_50 = frame_.uStack_28;
                  frame_.uStack_a4 = frame_.uStack_b0;
                }
                frame_.uStack_a8 = frame_.uStack_50;
              }
              else {
                *piVar9 = (int)&frame_.pvStack_b4;
                piVar9[1] = (int)&frame_.uStack_a8;
                piVar9[2] = (int)&frame_.uStack_4c;
                iVar2 = transfer_data_blocks_with_retry(pvVar7,uVar3,uVar4,uVar8,(int *)*piVar9,(int *)piVar9[1],
                                     (int *)piVar9[2]);
              }
              if (iVar2 != 0) {
                frame_.uStack_a8 = frame_.uStack_48;
                frame_.uStack_a4 = 0;
              }
              frame_.uStack_b0 = frame_.uStack_b0 - frame_.uStack_a4;
            }
          }
        }
      }
    }
  }
LAB_10542112:
  iVar1 = (frame_.uStack_8 - frame_.uStack_b0) - frame_.iStack_64;
  *param_4 = iVar1;
  if (iVar1 != 0) {
    frame_.piStack_54[2] = 0;
    frame_.piStack_54[7] = frame_.piStack_54[7] + *param_4;
    frame_.piStack_54[8] = frame_.uStack_a8;
    frame_.uStack_70 = frame_.piStack_54[7];
    if (frame_.uStack_58 < frame_.uStack_70) {
      frame_.piStack_54[4] = frame_.uStack_70;
      frame_.piStack_54[6] = frame_.uStack_a8;
    }
    fatfs_get_rtc_timestamp((uint32_t)&frame_.iStack_a0);
    *(ushort *)((int)frame_.piStack_54 + 0xe) =
         (ushort)(frame_.iStack_a0 / 2) | (ushort)(frame_.iStack_9c << 5) | (ushort)(frame_.iStack_98 << 0xb);
    *(ushort *)(frame_.piStack_54 + 3) = (frame_.sStack_8e + 1) * 0x20 | frame_.uStack_92 | (frame_.sStack_8a + -0x50) * 0x200;
  }
  return iVar2;
}
