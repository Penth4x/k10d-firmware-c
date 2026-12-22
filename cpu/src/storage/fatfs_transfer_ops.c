/* FatfsTransferOps (16 FATFS data transfer/block operation helpers) */
#include "frv_intrinsics.h"
#include "fatfs_chunk_ops.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_transfer_ops.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"

/* @k10d check_lens_update_status @ 0x10540162
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

uint32_t check_lens_update_status(void *param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  
  if ((*(byte *)((int)param_2 + 0x1f) & 0x10) == 0x10) {
    uVar1 = 0xffffffeb;
  }
  else if ((param_3 == 0) || ((*(byte *)((int)param_2 + 0x1f) & 1) == 0)) {
    uVar1 = validate_lens_fw_update_params((int)param_1,param_2);
  }
  else {
    uVar1 = 0xffffffe2;
  }
  return uVar1;
}

/* @k10d validate_and_dispatch_update_request @ 0x10540680
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 116 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_data_blocks_to_device 0x10540342)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "sdfs_node_pool.h"
int validate_and_dispatch_update_request(uint32_t param_1,int param_2)

{
  int iVar1;
  int *piStack_10;
  
  if (param_2 == 0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&piStack_10));
    if (iVar1 == 0) {
      if (*(int *)(*piStack_10 + 8) == 1) {
        iVar1 = *(int *)(*piStack_10 + 0xc);
        if (*(short *)(*(int *)(iVar1 + 100) + 0xe) == 0) {
          iVar1 = iterate_32byte_records((void *)(iVar1), (int)(piStack_10), (uint32_t)(param_2));
          if (iVar1 == -2) {
            iVar1 = 1;
          }
        }
        else {
          iVar1 = -6;
        }
      }
      else {
        iVar1 = -9;
      }
    }
  }
  return iVar1;
}

/* @k10d run_seven_step_state_sequence_10540d3c @ 0x10540d3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 402 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_two_buffer_transfer 0x10540886)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int run_seven_step_state_sequence_10540d3c(uint32_t param_1)

{
  void *pvVar1;
  int iVar2;
  uint32_t *puVar3;
  /* stock frame offsets 0x58..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_58[1];
    uint auStack_54[3];
    int iStack_48;
    uint8_t pad_0_[15];
    byte bStack_35;
    uint8_t pad_1_[20];
    char* pcStack_20;
    int* piStack_1c;
    uint uStack_18;
    void* pvStack_14;
  } frame_;
  puVar3 = (uint32_t *)frame_.auStack_58;
  iVar2 = dispatch_parsed_string_result((char *)param_1, &frame_.pvStack_14, (int *)&frame_.pcStack_20);
  pvVar1 = frame_.pvStack_14;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_14 + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_14 + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_14 + 0x78) = 0;
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_20,(int *)&frame_.uStack_18,(int *)frame_.auStack_54,
                             (int *)*puVar3);
        if (iVar2 == 0) {
          iVar2 = process_0x20_byte_records(frame_.pvStack_14,frame_.uStack_18,frame_.auStack_54);
        }
        else if (iVar2 == -0x191) {
          iVar2 = -0x1f6;
        }
        if (iVar2 == 0) {
          if ((frame_.bStack_35 & 0x10) == 0) {
            iVar2 = -0x14;
          }
          else if ((frame_.bStack_35 & 1) == 0) {
            iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_14,0xf,(int *)&frame_.piStack_1c,frame_.auStack_54);
            if (iVar2 == 0) {
              iVar2 = iterate_0x20_byte_records((void *)(frame_.pvStack_14), (uint)(frame_.iStack_48));
              if (iVar2 == 0) {
                iVar2 = init_buffer_with_0xe5_padding(frame_.pvStack_14,frame_.auStack_54);
                if (iVar2 == 0) {
                  if ((frame_.iStack_48 == 0) || (iVar2 = loop_process_param_blocks((void *)(frame_.pvStack_14), frame_.iStack_48), iVar2 == 0)) {
                    iVar2 = decrement_lens_update_step(0xf,frame_.piStack_1c);
                    if (iVar2 == 0) {
                      iVar2 = try_primary_then_fallback_loader(frame_.pvStack_14);
                    }
                    else {
                      try_primary_then_fallback_loader(frame_.pvStack_14);
                    }
                  }
                  else {
                    decrement_lens_update_step(0xf,frame_.piStack_1c);
                    try_primary_then_fallback_loader(frame_.pvStack_14);
                  }
                }
                else {
                  decrement_lens_update_step(0xf,frame_.piStack_1c);
                  try_primary_then_fallback_loader(frame_.pvStack_14);
                }
              }
              else {
                decrement_lens_update_step(0xf,frame_.piStack_1c);
              }
            }
          }
          else {
            iVar2 = -0x1e;
          }
        }
      }
    }
    else {
      iVar2 = -6;
    }
  }
  return iVar2;
}

/* @k10d run_seven_step_operation_sequence @ 0x10540ece
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Executes a multi-stage operation sequence with validation, state checks, and cleanup on
 *   failure.
 * summary:
 *   Validates the mode parameter (param_2) and initializes a context object via
 *   dispatch_parsed_string_result. It checks specific state fields in the context (offsets
 *   0x64, 0x7c) before proceeding through a chain of dependent calls
 *   (resolve_file_path_and_read, process_0x20_byte_records,
 *   allocate_and_link_event_node_105382e4, process_buffered_data_block). On success or
 *   failure, it ensures cleanup by calling decrement_lens_update_step and
 *   try_primary_then_fallback_loader, returning specific error codes for distinct failure
 *   modes.
 * @end */

int run_seven_step_operation_sequence(char *param_1,uint param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t *puVar3;
  /* stock frame offsets 0x5c..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_5c[1];
    uint8_t pad_0_[52];
    char* pcStack_24;
    uint uStack_20;
    int* piStack_1c;
    void* pvStack_18;
  } frame_;
  struct {   /* stock frame layout: SP-0x58 .. SP-0x38 (0x20 bytes) */
    uint auStack_58[3];  /* +0x00 */
    int iStack_4c;  /* +0x0c */
    uint8_t _pad_10[15];  /* +0x10 */
    byte bStack_39;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_58;
  puVar3 = (uint32_t *)frame_.auStack_5c;
  if ((param_2 & 0xffffffd8) == 0) {
    iVar2 = dispatch_parsed_string_result(param_1, &frame_.pvStack_18, (int *)&frame_.pcStack_24);
    pvVar1 = frame_.pvStack_18;
    if (iVar2 == 0) {
      if (*(short *)(*(int *)((int)frame_.pvStack_18 + 100) + 0xe) == 0) {
        if (*(int *)((int)frame_.pvStack_18 + 0x7c) == 1) {
          iVar2 = -0x1e;
        }
        else {
          *(uint32_t *)((int)frame_.pvStack_18 + 0x78) = 0;
          *puVar3 = 0;
          iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_24,(int *)&frame_.uStack_20,(int *)_cfg_58.auStack_58,
                               (int *)*puVar3);
          if (iVar2 == 0) {
            iVar2 = process_0x20_byte_records(frame_.pvStack_18,frame_.uStack_20,_cfg_58.auStack_58);
          }
          else if ((iVar2 == -0x191) && (iVar2 = 0, _cfg_58.iStack_4c == *(int *)((int)frame_.pvStack_18 + 0x28)))
          {
            iVar2 = -0x334;
          }
          if ((iVar2 == 0) &&
             (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_18,0x11,(int *)&frame_.piStack_1c,_cfg_58.auStack_58), iVar2 == 0))
          {
            if ((_cfg_58.bStack_39 & 0x10) != 0) {
              param_2 = param_2 | 0x10;
            }
            _cfg_58.bStack_39 = (byte)param_2;
            iVar2 = process_buffered_data_block(frame_.pvStack_18,_cfg_58.auStack_58);
            if (iVar2 == 0) {
              iVar2 = decrement_lens_update_step(0x11,frame_.piStack_1c);
              if (iVar2 == 0) {
                iVar2 = try_primary_then_fallback_loader(frame_.pvStack_18);
              }
              else {
                try_primary_then_fallback_loader(frame_.pvStack_18);
              }
            }
            else {
              decrement_lens_update_step(0x11,frame_.piStack_1c);
              try_primary_then_fallback_loader(frame_.pvStack_18);
            }
          }
        }
      }
      else {
        iVar2 = -6;
      }
    }
  }
  else {
    iVar2 = -0x16;
  }
  return iVar2;
}

/* @k10d populate_lens_info_struct @ 0x10541316
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 294 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_buffer_with_status_check 0x105411e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "fatfs_table_ops.h"
#include "fatfs_node_ops.h"
#include "sdfs_node_pool.h"
int populate_lens_info_struct(void *param_1,uint32_t *param_2)

{
  int iVar1;
  /* stock frame offsets 0x18..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int* piStack_18;
    int iStack_14;
  } frame_;
  if (param_2 == (uint32_t *)0x0) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = lookup_table_entry_by_match(param_1,&frame_.iStack_14);
    if (iVar1 == 0) {
      if (*(short *)(*(int *)(frame_.iStack_14 + 100) + 0xe) == 0) {
        iVar1 = allocate_and_link_event_node_105382e4(frame_.iStack_14,2,(int *)&frame_.piStack_18,(void *)0x0);
        if (iVar1 == 0) {
          *param_2 = *(uint32_t *)(frame_.iStack_14 + 0x10);
          param_2[1] = *(int *)(frame_.iStack_14 + 0x4c) + -2;
          iVar1 = FUN_1053db52((int)(frame_.iStack_14), (uint32_t *)(param_2 + 2));
          if (iVar1 == 0) {
            param_2[3] = *(uint32_t *)(frame_.iStack_14 + 0x74);
            param_2[4] = *(uint32_t *)(frame_.iStack_14 + 0x7c);
            *(short *)(param_2 + 5) = (short)*(uint32_t *)(frame_.iStack_14 + 0x44);
            *(short *)((int)param_2 + 0x16) = (short)*(uint32_t *)(frame_.iStack_14 + 0x40);
            param_2[7] = *puRam80014a40;
            iVar1 = FUN_1053e5c4((int)(frame_.iStack_14), (short *)(param_2 + 6));
            if (iVar1 == 0) {
              iVar1 = sdfs_node_pool_find_slot((int)(frame_.iStack_14), (short *)((int)param_2 + 0x1a));
              if (iVar1 == 0) {
                iVar1 = decrement_lens_update_step(2,frame_.piStack_18);
              }
              else {
                decrement_lens_update_step(2,frame_.piStack_18);
              }
            }
            else {
              decrement_lens_update_step(2,frame_.piStack_18);
            }
          }
          else {
            decrement_lens_update_step(2,frame_.piStack_18);
          }
        }
      }
      else {
        iVar1 = -6;
      }
    }
  }
  return iVar1;
}

/* @k10d dispatch_lens_fw_update_step_10541460 @ 0x10541460
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates a lens firmware update state and dispatches to the next step handler if the
 *   state is 2.
 * summary:
 *   Calls an unknown helper at 0x10538c70 to retrieve a state pointer. If the helper
 *   succeeds and the state field at offset 8 is 2, it calls fatfs_start_update_if_flag_clear with
 *   the value at offset 0xc. Otherwise, it returns -9. This fits the lens_firmware_update
 *   module context.
 * note: unreferenced in stock (no call, no ldi:32, no 32-bit pointer anywhere in the image)
 * @end */
#include "sdfs_node_pool.h"
#include "fatfs_block_io.h"

int dispatch_lens_fw_update_step_10541460(uint32_t param_1)

{
  int iVar1;
  int *piStack_c;
  
  iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&piStack_c));
  if (iVar1 == 0) {
    if (*(int *)(*piStack_c + 8) == 2) {
      iVar1 = fatfs_start_update_if_flag_clear((char *)(*(uint32_t *)(*piStack_c + 0xc)));
    }
    else {
      iVar1 = -9;
    }
  }
  return iVar1;
}

/* @k10d write_data_block_to_device @ 0x10541506
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 758 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after start_update_if_flag_clear 0x1054149a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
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

/* @k10d transfer_data_blocks_with_retry @ 0x105421b8
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates through data blocks, calling helper functions to process each block with a
 *   maximum of two retries per block.
 * summary:
 *   The function loops while a remaining count (_cfg_48.uStack_2c) is greater than or equal to a
 *   block size (_cfg_48.uStack_30). For each block, it calls allocate_lens_fw_buffer_1053d612 and
 *   dispatch_lens_fw_update_step_1053d1f0 to prepare data, then
 *   compute_indexed_lookup_value to process it. If processing fails with specific error
 *   codes, it retries up to two times. It updates progress pointers in param_5 and param_6
 *   and calls dispatch_lens_fw_update_step_1053d138 on failure to reset state.
 * @end */
#include "fatfs_node_ops.h"
#include "runtime_lib_ops.h"

/* WARNING: Instruction at (ram,0x10542200) overlaps instruction at (ram,0x105421fe)
    */

int transfer_data_blocks_with_retry(void *param_1,int param_2,int param_3,uint32_t param_4,int *param_5,int *param_6,
                int *param_7)

{
  struct {
    int iStack_48;
    int iStack_44;
    uint32_t uStack_40;
    int iStack_3c;
    int * piStack_38;
    int iStack_34;
    uint uStack_30;
    uint uStack_2c;
    uint uStack_28;
    int iStack_24;
  } _cfg_48;
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  uint32_t auStack_58[1];
  uint auStack_54 [3];
  int iStack_8;
  
  piVar5 = (int *)auStack_58;
  _cfg_48.iStack_48 = 0;
  _cfg_48.iStack_44 = 0;
  _cfg_48.uStack_2c = param_5[1];
  *param_7 = 0;
  _cfg_48.uStack_30 = *(uint *)((int)param_1 + 0x10);
  *param_6 = 0;
  param_6[1] = 0;
  iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,param_3,param_2,auStack_54);
  if ((iVar1 == 0) &&
     (iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,auStack_54[0],1,auStack_54 + 2), iVar1 == 0)) {
    auStack_54[1] = 1;
    iStack_8 = param_2;
    while (_cfg_48.uStack_30 <= _cfg_48.uStack_2c) {
      iVar4 = 2;
      while( true ) {
        iVar1 = allocate_lens_fw_buffer_1053d612(param_1,iStack_8,&_cfg_48.iStack_48);
        if (iVar1 < 0) goto code_r0x10542506;
        _cfg_48.uStack_40 = *(uint32_t *)((int)param_1 + 0x54);
        iVar1 = dispatch_lens_fw_update_step_1053d1f0((int)param_1,&_cfg_48.iStack_48);
        if (iVar1 < 0) goto code_r0x10542506;
        _cfg_48.iStack_3c = _cfg_48.iStack_44;
        if ((_cfg_48.iStack_44 == iStack_8) && (uVar2 = compute_modulo_10544c28(_cfg_48.uStack_2c,_cfg_48.uStack_30), uVar2 != 0)) {
          _cfg_48.iStack_44 = _cfg_48.iStack_3c + -1;
          iVar1 = rt_compute_indexed_lookup_value((int)param_1,*param_5,&_cfg_48.iStack_48,&_cfg_48.uStack_28);
          _cfg_48.iStack_44 = _cfg_48.iStack_44 + 1;
        }
        else {
          iVar1 = rt_compute_indexed_lookup_value((int)param_1,*param_5,&_cfg_48.iStack_48,&_cfg_48.uStack_28);
        }
        if (iVar1 == 0) break;
        if (((iVar1 == -6) || (iVar3 = merge_lens_fw_block_entry(param_1,&_cfg_48.iStack_48), iVar3 != 0)) ||
           (iVar1 = dispatch_lens_fw_update_step_1053d138(param_1,_cfg_48.iStack_48,*(uint32_t *)((int)param_1 + 0x54),0),
           iVar1 != 0)) goto code_r0x10542506;
        iVar4 = iVar4 + -1;
        if (iVar4 < 1) {
          return -0x38a;
        }
      }
      if ((*param_6 != 0) && (iVar1 = dispatch_lens_update_step((int)param_1,*param_6,_cfg_48.iStack_48), iVar1 < 0))
      goto code_r0x10542506;
      _cfg_48.uStack_2c = _cfg_48.uStack_2c - _cfg_48.uStack_28 * _cfg_48.uStack_30;
      *param_5 = _cfg_48.uStack_28 * _cfg_48.uStack_30 + *param_5;
      *param_6 = _cfg_48.iStack_48 + _cfg_48.uStack_28 + -1;
      iStack_8 = iStack_8 - _cfg_48.iStack_44;
      if (*param_7 == 0) {
        *param_7 = _cfg_48.iStack_48;
      }
    }
    if (_cfg_48.uStack_2c == 0) {
code_r0x105424ca:
      iVar1 = dispatch_lens_update_step((int)param_1,*param_6,auStack_54[2]);
      if (-1 < iVar1) {
        iVar1 = dispatch_lens_fw_update_step_1053d138(param_1,param_3,auStack_54[2],*param_7);
        param_6[1] = param_5[1] - _cfg_48.uStack_2c;
        return iVar1;
      }
    }
    else {
      _cfg_48.iStack_34 = param_5[1];
      iVar4 = 2;
      do {
        if (iStack_8 != 0) {
          iVar1 = allocate_lens_fw_buffer_1053d612(param_1,iStack_8,&_cfg_48.iStack_48);
          _cfg_48.piStack_38 = &_cfg_48.iStack_48;
          if (iVar1 < 0) goto code_r0x10542506;
          _cfg_48.uStack_40 = *(uint32_t *)((int)param_1 + 0x54);
          iVar1 = dispatch_lens_fw_update_step_1053d1f0((int)param_1,&_cfg_48.iStack_48);
          if ((iVar1 < 0) ||
             ((*param_6 != 0 && (iVar1 = dispatch_lens_update_step((int)param_1,*param_6,_cfg_48.iStack_48), iVar1 < 0)))
             ) goto code_r0x10542506;
        }
        uVar2 = auStack_54[0];
        param_5[1] = _cfg_48.uStack_2c;
        iVar1 = _cfg_48.iStack_48 + _cfg_48.iStack_44;
        *piVar5 = (int)&_cfg_48.iStack_24;
        iVar1 = write_2d_region_with_padding((int)(param_1), (int)(iVar1 + -1), (int)(uVar2), (uint32_t *)(param_5), (int *)(*piVar5));
        if (-1 < iVar1) {
          param_5[1] = _cfg_48.iStack_34;
          *param_6 = _cfg_48.iStack_48 + _cfg_48.iStack_44 + -1;
          _cfg_48.uStack_2c = _cfg_48.uStack_2c - _cfg_48.iStack_24;
          goto code_r0x105424ca;
        }
        if (((iVar1 == -6) || (iVar1 = merge_lens_fw_block_entry(param_1,&_cfg_48.iStack_48), iVar1 != 0)) ||
           ((iVar1 = dispatch_lens_update_step((int)param_1,*param_6,*(int *)((int)param_1 + 0x54)), iVar1 != 0
            || (iVar1 = dispatch_lens_update_step((int)param_1,_cfg_48.iStack_48 + _cfg_48.iStack_44 + -1,
                                     *(int *)((int)param_1 + 0x50)), iVar1 != 0))))
        goto code_r0x10542506;
        iVar4 = iVar4 + -1;
        iStack_8 = 1;
      } while (0 < iVar4);
      iVar1 = -0x38a;
    }
code_r0x10542506:
    if (*param_7 != 0) {
      dispatch_lens_fw_update_step_1053d138(param_1,*param_7,*(uint32_t *)((int)param_1 + 0x54),0);
    }
    *param_6 = param_3;
    param_6[1] = 0;
  }
  return iVar1;
}

/* @k10d transmit_data_block_with_retry @ 0x10542538
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Transmits a data block via a communication channel with up to two retries and error
 *   cleanup.
 * summary:
 *   The function prepares a communication context using
 *   dispatch_lens_fw_update_step_1053d2bc and merge_lens_fw_block_entry, then attempts to
 *   transmit the data block (param_2) up to two times using compute_indexed_lookup_value.
 *   It verifies the transmission result and attempts recovery via merge_lens_fw_block_entry
 *   and dispatch_lens_update_step on failure. On success, it stores the result in param_4
 *   and returns 0; on failure, it calls clear_lens_update_entry for cleanup and returns the
 *   error code.
 * @end */
#include "fatfs_node_ops.h"
#include "runtime_lib_ops.h"

int __attribute__((noinline, noipa)) transmit_data_block_with_retry(void *param_1,int param_2,uint param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  struct {   /* stock SP-0x3c .. SP-0x2c (local_3c+2 is 2-word entry passed to merge) */
    int local_3c[3];
    uint32_t uStack_30;
  
  uint8_t tail_[8];
} _cfg_3c;
  uint auStack_2c[2];
  
  iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)param_1,param_3,1,&auStack_2c[1]);
  if (iVar1 == 0) {
    _cfg_3c.uStack_30 = 1;
    _cfg_3c.local_3c[2] = param_3;
    iVar1 = merge_lens_fw_block_entry(param_1,_cfg_3c.local_3c + 2);
    if (iVar1 == 0) {
      _cfg_3c.local_3c[1] = 1;
      iVar3 = 2;
      do {
        iVar1 = allocate_lens_fw_buffer_1053d612(param_1,1,_cfg_3c.local_3c);
        if ((iVar1 != 0) || (iVar1 = dispatch_lens_update_step((int)param_1,_cfg_3c.local_3c[0],auStack_2c[1]), iVar1 != 0))
        goto LAB_1054262a;
        iVar1 = rt_compute_indexed_lookup_value((int)param_1,param_2,_cfg_3c.local_3c,&auStack_2c[0]);
        iVar2 = 0;
        if (iVar1 != 0) {
          if (((iVar1 == -6) || (iVar1 = merge_lens_fw_block_entry(param_1,_cfg_3c.local_3c), iVar1 != 0)) ||
             (iVar1 = dispatch_lens_update_step((int)param_1,_cfg_3c.local_3c[0],*(int *)((int)param_1 + 0x50)),
             iVar1 != 0)) goto LAB_1054262a;
          iVar2 = -0x38a;
        }
        iVar3 = iVar3 + -1;
        if (iVar2 == 0) goto LAB_10542608;
      } while (0 < iVar3);
      if (iVar2 == 0) {
LAB_10542608:
        iVar1 = dispatch_lens_update_step((int)param_1,param_3,*(int *)((int)param_1 + 0x50));
        if (iVar1 == 0) {
          *param_4 = _cfg_3c.local_3c[0];
          return 0;
        }
      }
      else {
        iVar1 = -0x38a;
      }
    }
  }
LAB_1054262a:
  clear_lens_update_entry(param_1,param_3);
  return iVar1;
}

/* @k10d fetch_and_verify_buffer_entry @ 0x10542640
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer, iteratively fetches data via a helper, and verifies a computed
 *   value against two target parameters.
 * summary:
 *   Allocates a 0x2a0-byte buffer using fatfs_pool_alloc. In a loop, it calls
 *   process_32_byte_record_stream_10539d34 to populate the buffer and reads a 32-bit value
 *   from the buffer (byte-swapped). If this value matches param_3, it updates *param_4 with
 *   a byte-swapped value and calls write_data_block_to_buffer. If it matches param_2 and a
 *   specific flag bit is set, it calls send_two_word_command_pair. The buffer is freed via
 *   fatfs_pool_free upon exit.
 * @end */
#include "sdfs_driver.h"

int fetch_and_verify_buffer_entry(void *param_1,uint param_2,uint param_3,uint *param_4)

{
  struct {
    uint uStack_34;
    int iStack_30;
    int iStack_2c;
    uint * puStack_28;
    uint uStack_24;
  } _cfg_34;
  void *pvVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint32_t *puVar5;
  uint32_t auStack_38[1];
  puVar5 = (uint32_t *)auStack_38;
  _cfg_34.uStack_24 = 1;
  pvVar1 = (void *)fatfs_pool_alloc((void *)0x2a0);
  if (pvVar1 == 0) {
    iVar2 = -0xc;
  }
  else {
    while( true ) {
      uVar4 = _cfg_34.uStack_24;
      uVar3 = *param_4;
      _cfg_34.puStack_28 = &_cfg_34.uStack_34;
      *puVar5 = (uintptr_t)(pvVar1);
      iVar2 = process_32_byte_record_stream_10539d34(param_1,uVar3,uVar4,(int *)&_cfg_34.uStack_34,(void *)*puVar5);
      if (iVar2 != 0) break;
      iVar2 = _cfg_34.iStack_2c + -1;
      uVar4 = ((int)(uint)*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x14) >> 8 |
              (*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x14) & 0xff) << 8) << 0x10 |
              (*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x1a) & 0xff) << 8 |
              (int)(uint)*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x1a) >> 8;
      if ((*(int *)((int)param_1 + 0x48) == 4) && (uVar4 == 0)) {
        uVar4 = *(uint *)((int)param_1 + 0x28);
      }
      if (uVar4 == param_3) {
        *(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x1a) =
             (ushort)((*param_4 & 0xffff) << 8) | (ushort)((*param_4 & 0xffff) >> 8);
        *(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x14) =
             (ushort)((*param_4 >> 0x10) << 8) | (ushort)(byte)(*param_4 >> 0x18);
        iVar2 = write_data_block_to_buffer(param_1,(int *)_cfg_34.puStack_28,pvVar1);
        if (iVar2 != 0) goto LAB_1054274c;
        *param_4 = _cfg_34.uStack_34;
        _cfg_34.uStack_24 = _cfg_34.iStack_30 + _cfg_34.iStack_2c;
      }
      else {
        if (((uVar4 != param_2) && ((*(byte *)((int)pvVar1 + iVar2 * 0x20 + 0xb) & 0x10) != 0)) &&
           (iVar2 = send_two_word_command_pair(param_1,uVar4,*param_4), iVar2 != 0)) goto LAB_1054274c;
        _cfg_34.uStack_24 = _cfg_34.iStack_30 + _cfg_34.iStack_2c;
      }
    }
    if (iVar2 == -2) {
      iVar2 = 0;
    }
LAB_1054274c:
    fatfs_pool_free(pvVar1);
  }
  return iVar2;
}

/* @k10d write_matching_entry_field @ 0x10542762
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates a buffer, iterates entries via a helper, and writes byte-swapped values into
 *   the entry whose 32-bit field matches a target.
 * summary:
 *   Allocates a 0x2a0-byte buffer via fatfs_pool_alloc. It loops over entries (stride
 *   0x20) using process_32_byte_record_stream_10539d34 to fetch/advance state. When the
 *   32-bit value composed from offsets 0x14 and 0x1a equals param_3, it stores byte-swapped
 *   halves of param_4 into those offsets and calls write_data_block_to_buffer to commit.
 *   The buffer is freed via fatfs_pool_free on exit. No firmware-specific
 *   strings or verified names appear in this function itself.
 * @end */
#include "sdfs_driver.h"

int write_matching_entry_field(void *param_1,int param_2,uint param_3,uint param_4)

{
  struct {
    int iStack_38;
    int iStack_34;
    int iStack_30;
    uint uStack_2c;
    uint uStack_28;
  } _cfg_38;
  void *pvVar1;
  int iVar2;
  uint uVar3;
  uint32_t *puVar4;
  uint32_t auStack_3c[1];
  int iStack_c;
  
  puVar4 = (uint32_t *)auStack_3c;
  pvVar1 = (void *)fatfs_pool_alloc((void *)0x2a0);
  if (pvVar1 == 0) {
    iVar2 = -0xc;
  }
  else {
    uVar3 = 1;
    if (param_2 != *(int *)((int)param_1 + 0x28)) {
      uVar3 = 3;
    }
    _cfg_38.uStack_28 = (param_4 & 0xffff) << 8 | (int)(param_4 & 0xffff) >> 8;
    _cfg_38.uStack_2c = (int)(param_4 >> 0x10) >> 8 | (param_4 >> 0x10) << 8;
    iStack_c = param_2;
    while( true ) {
      *puVar4 = (uintptr_t)(pvVar1);
      iVar2 = process_32_byte_record_stream_10539d34(param_1,iStack_c,uVar3,&_cfg_38.iStack_38,(void *)*puVar4);
      if (iVar2 != 0) break;
      iVar2 = _cfg_38.iStack_30 + -1;
      if ((((int)(uint)*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x14) >> 8 |
           (*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x14) & 0xff) << 8) << 0x10 |
          (*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x1a) & 0xff) << 8 |
          (int)(uint)*(ushort *)((int)pvVar1 + iVar2 * 0x20 + 0x1a) >> 8) == (int)param_3) {
        *(short *)((int)pvVar1 + iVar2 * 0x20 + 0x1a) = (short)_cfg_38.uStack_28;
        *(short *)((int)pvVar1 + iVar2 * 0x20 + 0x14) = (short)_cfg_38.uStack_2c;
        iVar2 = write_data_block_to_buffer(param_1,&_cfg_38.iStack_38,pvVar1);
        if (iVar2 != 0) goto LAB_1054283c;
        iStack_c = _cfg_38.iStack_38;
      }
      uVar3 = _cfg_38.iStack_34 + _cfg_38.iStack_30;
    }
    if (iVar2 == -2) {
      iVar2 = 0;
    }
LAB_1054283c:
    fatfs_pool_free(pvVar1);
  }
  return iVar2;
}

/* @k10d allocate_lens_update_context @ 0x10542852
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a two-block memory structure for the lens firmware update
 *   process.
 * summary:
 *   The function allocates a 0x14-byte header and a variable-sized payload (size derived
 *   from param_1+0x10) using fatfs_pool_alloc. It links these blocks, stores the header
 *   pointer in param_1+0x6c, and calls clear_lens_fw_update_info to initialize the update
 *   state. Returns 0 on success or -12 (0xfffffff4) on allocation failure.
 * @end */
#include "sdfs_driver.h"

uint32_t allocate_lens_update_context(void *param_1)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = *(int *)((int)param_1 + 0x10) + 8;
  puVar1 = (uint32_t *)fatfs_pool_alloc((void *)0x14);
  if (puVar1 == (uint32_t *)0x0) {
    uVar2 = 0xfffffff4;
  }
  else {
    iVar3 = fatfs_pool_alloc((void *)(iVar4));
    puVar1[2] = iVar3;
    if (iVar3 == 0) {
      fatfs_pool_free(puVar1);
      uVar2 = 0xfffffff4;
    }
    else {
      puVar1[1] = iVar4;
      *puVar1 = 1;
      *(uint32_t **)((int)param_1 + 0x6c) = puVar1;
      clear_lens_fw_update_info((int)param_1);
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d free_lens_fw_update_buffers @ 0x105428b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Releases two heap-allocated buffers referenced by a lens firmware update context
 *   structure.
 * summary:
 *   Checks if the pointer at offset 0x6c of the context structure is non-null. If so, it
 *   calls fatfs_pool_free on the pointer at offset 8 of that sub-structure and
 *   then on the sub-structure pointer itself, effectively freeing two memory allocations.
 *   Finally, it nulls out the pointer at offset 0x6c to prevent double-free. The module
 *   context indicates this is part of the lens firmware update process.
 * @end */
#include "sdfs_driver.h"

uint32_t free_lens_fw_update_buffers(void *param_1)

{
  if (*(int *)((int)param_1 + 0x6c) != 0) {
    fatfs_pool_free(*(void **)(*(int *)((int)param_1 + 0x6c) + 8));
    fatfs_pool_free(*(void **)((int)param_1 + 0x6c));
    *(uint32_t *)((int)param_1 + 0x6c) = 0;
  }
  return 0;
}

/* @k10d clear_lens_fw_update_info @ 0x105428ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */

void __attribute__((noinline, noipa)) clear_lens_fw_update_info(int param_1)

{
  uint32_t *puVar1;
  uint uVar2;
  uint *puVar3;
  
  puVar3 = *(uint **)(param_1 + 0x6c);
  puVar1 = (uint32_t *)puVar3[2];
  for (uVar2 = 0; uVar2 < *puVar3; uVar2 = uVar2 + 1) {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1 = puVar1 + 3;
  }
  puVar3[3] = *puVar3;
  puVar3[4] = 0xffffffff;
  return;
}

/* @k10d lens_fw_get_block_ptr @ 0x1054291a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates a block index and returns a pointer to the lens firmware block descriptor,
 *   initializing it if necessary.
 * summary:
 *   Checks if param_2 is a valid index (1-based) within the limit stored at param_1+0x4c.
 *   If valid, it calculates the offset for the block using the stride at param_1+0x14 and
 *   base at param_1+0x38. It retrieves the descriptor pointer from param_1+0x6c and, if the
 *   descriptor is uninitialized (flag at offset 4 is 1), calls
 *   transfer_data_via_virtual_method and write_buffer_via_virtual_method to populate it.
 *   Finally, it stores the descriptor pointer in *param_3 and returns 0, or -999 if the
 *   index is invalid.
 * @end */
#include "fatfs_media_io.h"

int __attribute__((noinline, noipa)) lens_fw_get_block_ptr(void *param_1,uint param_2,int *param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  int iStack_20;
  
  bVar1 = false;
  if ((1 < param_2) && (param_2 <= *(uint *)((int)param_1 + 0x4c))) {
    bVar1 = true;
  }
  if (bVar1) {
    iVar5 = *(int *)((int)param_1 + 0x38) + (param_2 - 2) * *(uint *)((int)param_1 + 0x14);
    piVar4 = *(int **)(*(int *)((int)param_1 + 0x6c) + 8);
    if (iVar5 != *piVar4) {
      if ((piVar4[1] == 1) &&
         (iVar2 = transfer_data_via_virtual_method((int)param_1,*piVar4,*(uint *)((int)param_1 + 0x14),(int)(piVar4 + 2)
                               ,&iStack_20), iVar2 != 0)) {
        return iVar2;
      }
      uVar3 = *(uint *)((int)param_1 + 0x14);
      /* stock passes the local's address (fp-4) as the fifth, stack, argument -- as in the call above */
      iVar2 = write_buffer_via_virtual_method(param_1,iVar5,uVar3,piVar4 + 2,&iStack_20);
      if (iVar2 != 0) {
        return iVar2;
      }
      *piVar4 = iVar5;
      piVar4[1] = 0;
    }
    *param_3 = (int)piVar4;
    return 0;
  }
  return -999;
}

/* @k10d clear_lens_update_entry @ 0x105429bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Clears a specific entry in a lens firmware update table if the index matches the
 *   current count.
 * summary:
 *   The function accesses a structure at param_1, retrieving a pointer to a count or index
 *   variable from offset 0x6c. It calculates an expected value using the count at offset
 *   0x38 and a stride at offset 0x14. If the calculated value matches the value at the
 *   target pointer, it sets that pointer's value to zero, effectively clearing or
 *   invalidating the entry.
 * @end */

void __attribute__((noinline, noipa)) clear_lens_update_entry(void *param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(*(int *)((int)param_1 + 0x6c) + 8);
  if (*(int *)((int)param_1 + 0x38) + (param_2 + -2) * *(int *)((int)param_1 + 0x14) == *piVar1) {
    *piVar1 = 0;
  }
  return;
}

/* @k10d init_param_struct_and_dispatch_1054019a @ 0x1054019a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Initializes fields in param_2 using a helper, then calls a dispatch function and a
 *   conditional secondary handler.
 * summary:
 *   The function clears a field at offset 0x78 in param_1 and saves/clears fields at
 *   offsets 0xc and 0x10 in param_2. It calls fatfs_get_rtc_timestamp to populate a
 *   local stack buffer, then packs these values into 16-bit fields at offsets 0x14, 0x16,
 *   and 0x1c in param_2. It then calls process_buffered_data_block with both parameters; if
 *   that returns 0 and the saved value from param_2+0xc is non-zero, it calls
 *   dispatch_lens_fw_update_step_1053d138 with param_1, the saved value, a field from
 *   param_1+0x54, and 0.
 * @end */

__attribute__((noinline, noipa)) int init_param_struct_and_dispatch_1054019a(int param_1,void *param_2)

{
  int tm_buf[6];
  int iVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0x78) = 0;
  iVar2 = *(int *)((int)param_2 + 0xc);
  *(uint32_t *)((int)param_2 + 0x10) = 0;
  *(uint32_t *)((int)param_2 + 0xc) = 0;
  fatfs_get_rtc_timestamp((uint32_t)tm_buf);
  *(ushort *)((int)param_2 + 0x16) =
       (ushort)(tm_buf[0] / 2) | (ushort)(tm_buf[1] << 5) | (ushort)(tm_buf[2] << 0xb);
  *(ushort *)((int)param_2 + 0x14) =
       (ushort)(((short)tm_buf[4] + 1) * 0x20 | (ushort)tm_buf[3] | ((short)tm_buf[5] + -0x50) * 0x200);
  *(uint16_t *)((int)param_2 + 0x1c) = *(uint16_t *)((int)param_2 + 0x14);
  iVar1 = process_buffered_data_block((void *)(param_1),(void *)(param_2));
  if (iVar1 == 0) {
    if (iVar2 == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = dispatch_lens_fw_update_step_1053d138((void *)(param_1),(uint)(iVar2),(uint)(*(uint32_t *)(param_1 + 0x54)),(uint)(0));
    }
  }
  return iVar1;
}
