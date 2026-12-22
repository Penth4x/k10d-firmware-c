/* @k10d write_data_block_to_device @ 0x10541506
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 758 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after start_update_if_flag_clear 0x1054149a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
#include "sdfs_driver.h"
int write_data_block_to_device(uint32_t param_1,uint param_2,uint *param_3)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0xfc..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_fc[1];
    uint auStack_f8[3];
    uint uStack_ec;
    uint uStack_e8;
    ushort uStack_e4;
    ushort uStack_e2;
    uint8_t pad_0_[7];
    byte bStack_d9;
    uint8_t pad_1_[20];
    uint8_t auStack_c4[4];
    int iStack_c0;
    int iStack_bc;
    int iStack_b8;
    int iStack_b4;
    uint8_t pad_2_[2];
    ushort uStack_ae;
    uint8_t pad_3_[2];
    short sStack_aa;
    uint8_t pad_4_[2];
    short sStack_a6;
    uint8_t pad_5_[12];
    int iStack_98;
    int iStack_94;
    int iStack_90;
    uint8_t pad_6_[2];
    ushort uStack_8a;
    uint8_t pad_7_[2];
    short sStack_86;
    uint8_t pad_8_[2];
    short sStack_82;
    uint8_t pad_9_[12];
    void* pvStack_74;
    uint uStack_70;
    uint uStack_6c;
    uint uStack_68;
    uint uStack_64;
    uint uStack_60;
    uint uStack_5c;
    uint uStack_58;
    uint uStack_54;
    uint uStack_50;
    int iStack_4c;
    uint uStack_48;
    uint uStack_44;
    char* pcStack_40;
    uint uStack_3c;
    uint uStack_38;
    void* pvStack_34;
    int* piStack_30;
    uint uStack_2c;
    int iStack_28;
    uint uStack_24;
    uint uStack_20;
    uint8_t tail_[4];
  } frame_;
  piVar6 = (int *)frame_.auStack_fc;
  frame_.iStack_4c = 0;
  if (param_3 == (uint *)0x0) {
    return -0x16;
  }
  iVar2 = dispatch_parsed_string_result((char *)(param_1),(uint32_t *)(&frame_.pvStack_34),(int *)(&frame_.pcStack_40));
  pvVar1 = frame_.pvStack_34;
  if (iVar2 != 0) {
    return iVar2;
  }
  if (*(short *)(*(int *)((int)frame_.pvStack_34 + 100) + 0xe) != 0) {
    return -6;
  }
  if (*(int *)((int)frame_.pvStack_34 + 0x7c) == 1) {
    return -0x1e;
  }
  *(uint32_t *)((int)frame_.pvStack_34 + 0x78) = 0;
  *piVar6 = 0;
  iVar2 = resolve_file_path_and_read((int)pvVar1,(char *)(frame_.pcStack_40),(int *)&frame_.uStack_3c,(int *)frame_.auStack_f8,(int *)*piVar6);
  if (iVar2 != 0) {
    if (iVar2 != -0x191) {
      return iVar2;
    }
    return -0x15;
  }
  iVar2 = process_0x20_byte_records((void *)(frame_.pvStack_34),(uint)(frame_.uStack_3c),(uint *)(frame_.auStack_f8));
  if (iVar2 != 0) {
    return iVar2;
  }
  if ((frame_.bStack_d9 & 0x10) == 0x10) {
    return -0x15;
  }
  iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_34,(ushort)(7),(int *)&frame_.piStack_30,(void *)(frame_.auStack_f8));
  if (iVar2 != 0) goto code_r0x10541a40;
  iVar2 = validate_lens_fw_update_params((int)frame_.pvStack_34,(void *)(frame_.auStack_f8));
  if (iVar2 == 0) {
    frame_.uStack_48 = frame_.uStack_e8;
    *param_3 = frame_.uStack_e8;
    if ((frame_.bStack_d9 & 1) == 0) {
      if (param_2 == frame_.uStack_e8) {
        iVar2 = 0;
      }
      else {
        uVar5 = *(uint *)((int)frame_.pvStack_34 + 0x10);
        if (frame_.uStack_e8 < param_2) {
          frame_.uStack_6c = frame_.uStack_ec;
          if (frame_.uStack_ec == 0) {
            frame_.uStack_38 = 0;
          }
          else {
            uVar3 = ((uint)(frame_.uStack_e8 - 1) / (uint)(uVar5));
            iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_34,(uint)(frame_.uStack_6c),(int)(uVar3),(uint *)(&frame_.uStack_38));
            if (iVar2 != 0) goto code_r0x10541a2e;
          }
          frame_.uStack_50 = frame_.uStack_38;
          uVar3 = ((uint)(frame_.uStack_48) % (uint)(uVar5));
          pvVar1 = frame_.pvStack_34;
          iVar2 = param_2 - frame_.uStack_48;
          iVar4 = transfer_buffer_block((void *)(pvVar1), (uint)(uVar3), (uint)(iVar2), (uint *)(frame_.auStack_c4), (uint *)(&frame_.uStack_38));
          frame_.uStack_68 = frame_.uStack_ec;
          if (frame_.uStack_ec == 0) {
            frame_.uStack_ec = frame_.uStack_38;
          }
          else if (frame_.uStack_50 != frame_.uStack_38) {
            if (frame_.uStack_ec == frame_.uStack_50) {
              frame_.uStack_ec = frame_.uStack_38;
            }
            else {
              uVar5 = ((uint)(frame_.uStack_48 - 1) / (uint)(uVar5));
              iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_34,(uint)(frame_.uStack_68),(int)(uVar5 - 1),(uint *)(&frame_.uStack_2c));
              if ((iVar2 != 0) ||
                 (iVar2 = dispatch_lens_update_step((int)frame_.pvStack_34,(uint)(frame_.uStack_2c),(int)(frame_.uStack_38)), iVar2 != 0))
              goto code_r0x10541a2e;
            }
          }
          frame_.uStack_e8 = frame_.uStack_e8 + frame_.iStack_c0;
          if (param_2 < frame_.uStack_e8) {
            frame_.uStack_e8 = param_2;
          }
          iVar2 = frame_.iStack_4c;
          if (((iVar4 == 0) || (iVar2 = iVar4, iVar4 == -0x1c)) &&
             (frame_.iStack_4c = iVar2, iVar2 = lens_fw_update_step_1053db22((int)(frame_.pvStack_34)), iVar2 == 0)) {
            fatfs_get_rtc_timestamp((uint32_t)(&frame_.iStack_bc));
            frame_.uStack_e2 = (ushort)(frame_.iStack_bc / 2) | (ushort)(frame_.iStack_b8 << 5) |
                        (ushort)(frame_.iStack_b4 << 0xb);
            frame_.uStack_e4 = (frame_.sStack_aa + 1) * 0x20 | frame_.uStack_ae | (frame_.sStack_a6 + -0x50) * 0x200;
            iVar2 = process_buffered_data_block((void *)(frame_.pvStack_34),(void *)(frame_.auStack_f8));
          }
        }
        else {
          frame_.uStack_e8 = param_2;
          fatfs_get_rtc_timestamp((uint32_t)(&frame_.iStack_98));
          frame_.uStack_e2 = (ushort)(frame_.iStack_98 / 2) | (ushort)(frame_.iStack_94 << 5) |
                      (ushort)(frame_.iStack_90 << 0xb);
          frame_.uStack_e4 = (frame_.sStack_86 + 1) * 0x20 | frame_.uStack_8a | (frame_.sStack_82 + -0x50) * 0x200;
          if (param_2 == 0) {
            frame_.uStack_38 = frame_.uStack_ec;
            frame_.uStack_ec = 0;
            iVar2 = process_buffered_data_block((void *)(frame_.pvStack_34),(void *)(frame_.auStack_f8));
            if ((iVar2 == 0) &&
               (iVar2 = dispatch_lens_fw_update_step_1053d138((void *)(frame_.pvStack_34),(uint)(frame_.uStack_38),(uint)(*(uint32_t *)((int)frame_.pvStack_34 + 0x54)),(uint)(0))
               , iVar2 == 0)) goto code_r0x10541a12;
          }
          else {
            iVar2 = process_buffered_data_block((void *)(frame_.pvStack_34),(void *)(frame_.auStack_f8));
            if (iVar2 == 0) {
              frame_.pvStack_74 = frame_.pvStack_34;
              frame_.uStack_70 = frame_.uStack_ec;
              frame_.uStack_60 = param_2 - 1;
              frame_.uStack_5c = ((uint)(frame_.uStack_60) / (uint)(uVar5));
              iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_74,(uint)(frame_.uStack_70),(int)(frame_.uStack_5c),(uint *)(&frame_.uStack_38));
              if (iVar2 == 0) {
                frame_.uStack_54 = ((uint)(frame_.uStack_48) / (uint)(uVar5));
                uVar3 = ((uint)(frame_.uStack_48) % (uint)(uVar5));
                if (uVar3 != 0) {
                  frame_.uStack_54 = frame_.uStack_54 + 1;
                }
                frame_.uStack_58 = ((uint)(param_2) / (uint)(uVar5));
                frame_.uStack_64 = ((uint)(param_2) % (uint)(uVar5));
                if (frame_.uStack_64 != 0) {
                  frame_.uStack_58 = frame_.uStack_58 + 1;
                }
                if ((frame_.uStack_54 <= frame_.uStack_58) ||
                   (iVar2 = dispatch_lens_fw_update_step_1053d138((void *)(frame_.pvStack_34),(uint)(frame_.uStack_38),(uint)(*(uint32_t *)((int)frame_.pvStack_34 + 0x54)),(uint)(*(uint32_t *)((int)frame_.pvStack_34 + 0x54))), iVar2 == 0)) {
                  frame_.uStack_44 = frame_.uStack_64;
                  if (frame_.uStack_64 == 0) {
code_r0x10541a12:
                    if (iVar2 == 0) {
                      iVar2 = lens_fw_update_step_1053db22((int)(frame_.pvStack_34));
                      goto code_r0x10541a2e;
                    }
                  }
                  else {
                    iVar2 = write_data_block_with_offset((void *)(frame_.pvStack_34),(int)(frame_.uStack_38),(uint)(frame_.uStack_64));
                    if (iVar2 != -5) goto code_r0x10541a12;
                    iVar2 = lens_fw_get_block_ptr((void *)(frame_.pvStack_34),(uint)(frame_.uStack_38),(int *)(&frame_.iStack_28));
                    if (iVar2 != 0) {
                      iVar2 = -0x389;
                      goto code_r0x10541a12;
                    }
                    memset((void *)(frame_.iStack_28 + 8 + frame_.uStack_44),0,uVar5 - frame_.uStack_44);
                    iVar2 = transmit_data_block_with_retry((void *)(frame_.pvStack_34),(int)(frame_.iStack_28 + 8),(uint)(frame_.uStack_38),(int *)&frame_.uStack_24);
                    clear_lens_update_entry((void *)(frame_.pvStack_34),(int)(frame_.uStack_38));
                    if (iVar2 == 0) {
                      if (frame_.uStack_ec == frame_.uStack_38) {
                        frame_.uStack_ec = frame_.uStack_24;
                        iVar2 = process_buffered_data_block((void *)(frame_.pvStack_34),(void *)(frame_.auStack_f8));
                      }
                      else {
                        iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_34,(uint)(frame_.uStack_ec),(int)(frame_.uStack_5c - 1),(uint *)(&frame_.uStack_20));
                        if (iVar2 != 0) goto code_r0x10541a24;
                        iVar2 = dispatch_lens_update_step((int)frame_.pvStack_34,(uint)(frame_.uStack_20),(int)(frame_.uStack_24));
                      }
                      goto code_r0x10541a12;
                    }
                  }
code_r0x10541a24:
                  lens_fw_update_step_1053db22((int)(frame_.pvStack_34));
                }
              }
            }
          }
        }
      }
    }
    else {
      iVar2 = -0x1e;
    }
  }
code_r0x10541a2e:
  *param_3 = frame_.uStack_e8;
  decrement_lens_update_step((uint16_t)(7),(int *)(frame_.piStack_30));
code_r0x10541a40:
  if (frame_.iStack_4c != 0) {
    iVar2 = frame_.iStack_4c;
  }
  return iVar2;
}
