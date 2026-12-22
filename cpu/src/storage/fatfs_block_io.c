/* FatfsBlockIo (12 flat C FATFS data transfer & block I/O helpers) */
#include "frv_intrinsics.h"
#include "fatfs_chunk_ops.h"
#include "fatfs_transfer_ops.h"
#include "fatfs_table_ops.h"
#include "fatfs_media_io.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_block_io.h"
#include "fatfs_node_ops.h"
#include "fatfs_sector_ops.h"
#include "fatfs_dir_ops.h"

/* @k10d execute_lens_operation @ 0x10540236
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 264 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after prepare_and_dispatch_two_structs 0x1054019c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_node_pool.h"
#include "fatfs_dirent_ops.h"
#include "fatfs_ctx_ops.h"
int fatfs_opendir(uint32_t param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t *puVar3;
  /* stock frame offsets 0x90..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_90[1];
    uint auStack_8c[3];
    uint32_t uStack_80;
    uint8_t pad_0_[15];
    byte bStack_6d;
    uint8_t pad_1_[20];
    int* piStack_58;
    uint16_t uStack_54;
    uint16_t uStack_52;
    uint8_t pad_2_[8];
    uint32_t uStack_48;
    uint32_t uStack_44;
    uint8_t pad_3_[4];
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    char* pcStack_24;
    uint uStack_20;
    void* pvStack_1c;
  } frame_;
  puVar3 = (uint32_t *)frame_.auStack_90;
  if (param_2 == 0) {
    iVar2 = -0x16;
  }
  else {
    iVar2 = dispatch_parsed_string_result((char *)param_1,(uint32_t *)&frame_.pvStack_1c,(int *)&frame_.pcStack_24);
    pvVar1 = frame_.pvStack_1c;
    if (iVar2 == 0) {
      if (*(short *)(*(int *)((int)frame_.pvStack_1c + 100) + 0xe) == 0) {
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_24,(int *)&frame_.uStack_20,(int *)frame_.auStack_8c,
                             (int *)*puVar3);
        if ((iVar2 == -0x191) ||
           ((iVar2 == 0 && (iVar2 = process_0x20_byte_records(frame_.pvStack_1c,frame_.uStack_20,frame_.auStack_8c), iVar2 == 0)))) {
          if ((frame_.bStack_6d & 0x10) == 0) {
            iVar2 = -0x14;
          }
          else {
            iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_1c,0x14,(int *)&frame_.piStack_58,frame_.auStack_8c);
            if (iVar2 == 0) {
              frame_.uStack_52 = 0;
              frame_.uStack_54 = 0x14;
              frame_.uStack_48 = 0;
              frame_.uStack_44 = frame_.uStack_80;
              frame_.uStack_3c = 1;
              frame_.uStack_38 = frame_.uStack_80;
              frame_.uStack_34 = 1;
              frame_.uStack_30 = 0;
              frame_.uStack_2c = 0;
              frame_.uStack_28 = 0;
              iVar2 = sdfs_node_pool_alloc_and_link((int)(frame_.pvStack_1c), (int *)(&frame_.piStack_58), (uint *)(param_2));
              if (iVar2 == 0) {
                iVar2 = 0;
              }
              else {
                decrement_lens_update_step(0x14,frame_.piStack_58);
              }
            }
          }
        }
      }
      else {
        iVar2 = -6;
      }
    }
  }
  return iVar2;
}

/* @k10d write_data_blocks_to_device @ 0x1054033e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 834 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after execute_lens_operation 0x10540238)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_node_pool.h"
/* WARNING: Removing unreachable block (ram,0x1054042a) */

int fatfs_read(uint32_t param_1,int param_2,uint param_3,int *param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  /* stock frame offsets 0x60..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_60;
    uint uStack_5c;
    uint uStack_58;
    uint uStack_54;
    uint uStack_50;
    uint uStack_4c;
    int iStack_48;
    int iStack_44;
    int iStack_40;
    uint32_t uStack_3c;
    uint uStack_38;
    uint* puStack_34;
    uint32_t uStack_30;
    int iStack_2c;
    int* piStack_28;
  } frame_;
  if ((param_2 == 0) || (param_4 == (int *)0x0)) {
    iVar1 = -0x16;
  }
  else {
    *param_4 = 0;
    iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&frame_.piStack_28));
    if (iVar1 == 0) {
      if (*(int *)(*frame_.piStack_28 + 8) == 2) {
        if ((*(ushort *)((int)frame_.piStack_28 + 6) & 1) == 0) {
          if (((uint)frame_.piStack_28[7] < (uint)frame_.piStack_28[4]) && (frame_.piStack_28[5] != 0)) {
            if (param_3 == 0) {
              iVar1 = 0;
            }
            else if (frame_.piStack_28[8] == 0) {
              iVar1 = -999;
            }
            else {
              frame_.iStack_2c = *(int *)(*frame_.piStack_28 + 0xc);
              if (*(short *)(*(int *)(frame_.iStack_2c + 100) + 0xe) == 0) {
                iVar1 = 0;
                frame_.iStack_44 = 0;
                frame_.iStack_60 = param_2;
                if (frame_.piStack_28[7] == 0) {
                  frame_.uStack_54 = frame_.piStack_28[5];
                  frame_.uStack_58 = 0;
                }
                else {
                  frame_.uStack_58 = compute_modulo_10544c28(frame_.piStack_28[7],*(uint *)(frame_.iStack_2c + 0x10));
                  if (frame_.uStack_58 == 0) {
                    iVar1 = dispatch_lens_fw_update_step_1053d2bc(frame_.iStack_2c,frame_.piStack_28[8],1,&frame_.uStack_54);
                    if (iVar1 != 0) {
LAB_10540650:
                      *param_4 = frame_.iStack_60 - param_2;
                      if (frame_.iStack_60 - param_2 == 0) {
                        return iVar1;
                      }
                      frame_.piStack_28[8] = frame_.iStack_48;
                      frame_.piStack_28[7] = frame_.piStack_28[7] + *param_4;
                      return iVar1;
                    }
                  }
                  else {
                    frame_.uStack_54 = frame_.piStack_28[8];
                  }
                }
                iVar4 = frame_.iStack_2c;
                if ((uint)(frame_.piStack_28[4] - frame_.piStack_28[7]) < param_3) {
                  param_3 = frame_.piStack_28[4] - frame_.piStack_28[7];
                }
                frame_.uStack_50 = 0;
                frame_.uStack_4c = 0;
                frame_.uStack_5c = param_3;
                uVar2 = unsigned_divide(frame_.uStack_58 + param_3,*(uint *)(frame_.iStack_2c + 0x10));
                uVar3 = compute_modulo_10544c28(frame_.uStack_58 + frame_.uStack_5c,*(uint *)(iVar4 + 0x10));
                if (uVar3 != 0) {
                  uVar2 = uVar2 + 1;
                }
                if (frame_.piStack_28[0xb] != 0) {
                  iVar4 = frame_.piStack_28[0xb];
                  frame_.uStack_30 = 0;
                  iVar5 = 0;
                  frame_.uStack_3c = 1;
                  frame_.iStack_40 = 8;
                  do {
                    if ((*(uint *)(iVar5 + iVar4) <= frame_.uStack_54) &&
                       (frame_.uStack_54 < (uint)(*(int *)(iVar4 + iVar5 + 4) + *(int *)(iVar5 + iVar4))))
                    {
                      frame_.uStack_50 = *(int *)(iVar4 + iVar5 + 4) -
                                  (frame_.uStack_54 - *(int *)(iVar5 + iVar4));
                      if (uVar2 < frame_.uStack_50) {
                        frame_.uStack_50 = uVar2;
                      }
                      iVar1 = calculate_lens_fw_transfer_bounds((int)(frame_.iStack_2c), (int *)(&frame_.uStack_54), (uint32_t *)(&frame_.iStack_60), (int *)(&frame_.iStack_48));
                      frame_.uStack_58 = 0;
                      frame_.iStack_60 = frame_.iStack_60 + frame_.iStack_44;
                      frame_.uStack_5c = frame_.uStack_5c - frame_.iStack_44;
                      uVar2 = uVar2 - frame_.uStack_50;
                      if (iVar1 < 0) goto LAB_10540650;
                      if (frame_.uStack_5c == 0) break;
                      if (frame_.iStack_40 == 0x40) {
                        frame_.uStack_54 = frame_.piStack_28[0xc];
                        frame_.uStack_50 = 0;
                        frame_.uStack_4c = 0;
                        break;
                      }
                      if (*(int *)(frame_.iStack_40 + iVar4) == 0) {
                        iVar1 = -0x390;
                        goto LAB_10540650;
                      }
                      frame_.uStack_54 = *(uint *)(frame_.iStack_40 + iVar4);
                    }
                    frame_.iStack_40 = frame_.iStack_40 + 8;
                    iVar5 = iVar5 + 8;
                  } while (frame_.iStack_40 < 0x48);
                }
                do {
                  if (frame_.uStack_5c == 0) goto LAB_10540650;
                  frame_.uStack_38 = frame_.uStack_54;
                  if ((frame_.uStack_54 < 2) || (*(uint *)(frame_.iStack_2c + 0x4c) < frame_.uStack_54)) {
                    iVar1 = -0x390;
                    goto LAB_10540650;
                  }
                  iVar1 = dispatch_lens_fw_update(frame_.iStack_2c,uVar2,&frame_.uStack_54);
                  if (iVar1 < 0) goto LAB_10540650;
                  if (uVar2 < frame_.uStack_50) {
                    frame_.uStack_50 = uVar2;
                  }
                  frame_.puStack_34 = &frame_.uStack_54;
                  iVar1 = calculate_lens_fw_transfer_bounds((int)(frame_.iStack_2c), (int *)(&frame_.uStack_54), (uint32_t *)(&frame_.iStack_60), (int *)(&frame_.iStack_48));
                  frame_.uStack_58 = 0;
                  frame_.iStack_60 = frame_.iStack_60 + frame_.iStack_44;
                  frame_.uStack_5c = frame_.uStack_5c - frame_.iStack_44;
                  uVar2 = uVar2 - frame_.uStack_50;
                  if (iVar1 < 0) goto LAB_10540650;
                  frame_.uStack_54 = frame_.uStack_4c;
                } while( true );
              }
              iVar1 = -6;
            }
          }
          else {
            iVar1 = -0x1f5;
          }
        }
        else {
          iVar1 = -0x1ff;
        }
      }
      else {
        iVar1 = -9;
      }
    }
  }
  return iVar1;
}

/* @k10d run_seven_step_state_sequence_105406f4 @ 0x105406f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Executes a gated, multi-step state transition sequence with conditional cleanup on
 *   failure.
 * summary:
 *   The function calls dispatch_parsed_string_result to initialize a context object, then
 *   checks several state fields and flags (e.g., bit 0x10 and bit 0 of a byte at offset
 *   0x35). If conditions are met, it proceeds through a chain of calls
 *   (resolve_file_path_and_read, process_0x20_byte_records, validate_lens_fw_update_params,
 *   allocate_and_link_event_node_105382e4, init_buffer_with_0xe5_padding,
 *   dispatch_lens_fw_update_step_1053d138, try_primary_then_fallback_loader). On failure at
 *   any step, it invokes decrement_lens_update_step and try_primary_then_fallback_loader
 *   for cleanup. The specific subsystem is not identifiable from the pseudocode alone.
 * @end */
#include "funcs.h"

int fatfs_unlink(char *param_1)

{
  void *pvVar1;
  int iVar2;
  uint32_t *puVar3;
  /* stock frame offsets 0x58..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_58[1];
    uint8_t pad_0_[52];
    char* pcStack_20;
    int* piStack_1c;
    uint uStack_18;
    void* pvStack_14;
  } frame_;
  struct {   /* stock frame layout: SP-0x54 .. SP-0x34 (0x20 bytes) */
    uint auStack_54[3];  /* +0x00 */
    int iStack_48;  /* +0x0c */
    uint8_t _pad_10[15];  /* +0x10 */
    byte bStack_35;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_54;
  puVar3 = (uint32_t *)frame_.auStack_58;
  iVar2 = dispatch_parsed_string_result(param_1, &frame_.pvStack_14, (int *)&frame_.pcStack_20);
  pvVar1 = frame_.pvStack_14;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_14 + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_14 + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_14 + 0x78) = 0;
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_20,(int *)&frame_.uStack_18,(int *)_cfg_54.auStack_54,
                             (int *)*puVar3);
        if (iVar2 == 0) {
          iVar2 = process_0x20_byte_records(frame_.pvStack_14,frame_.uStack_18,_cfg_54.auStack_54);
          if (iVar2 == 0) {
            if ((_cfg_54.bStack_35 & 0x10) == 0) {
              if ((_cfg_54.bStack_35 & 1) == 0) {
                iVar2 = validate_lens_fw_update_params((int)frame_.pvStack_14,_cfg_54.auStack_54);
                if ((iVar2 == 0) &&
                   (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_14,0xe,(int *)&frame_.piStack_1c,_cfg_54.auStack_54),
                   iVar2 == 0)) {
                  iVar2 = init_buffer_with_0xe5_padding(frame_.pvStack_14,_cfg_54.auStack_54);
                  if (iVar2 == 0) {
                    if ((_cfg_54.iStack_48 == 0) ||
                       (iVar2 = dispatch_lens_fw_update_step_1053d138(frame_.pvStack_14,_cfg_54.iStack_48,
                                             *(uint32_t *)((int)frame_.pvStack_14 + 0x54),0), iVar2 == 0)
                       ) {
                      iVar2 = try_primary_then_fallback_loader(frame_.pvStack_14);
                      if (iVar2 == 0) {
                        iVar2 = decrement_lens_update_step(0xe,frame_.piStack_1c);
                      }
                      else {
                        decrement_lens_update_step(0xe,frame_.piStack_1c);
                      }
                    }
                    else {
                      decrement_lens_update_step(0xf,frame_.piStack_1c);
                      try_primary_then_fallback_loader(frame_.pvStack_14);
                    }
                  }
                  else {
                    decrement_lens_update_step(0xe,frame_.piStack_1c);
                    try_primary_then_fallback_loader(frame_.pvStack_14);
                  }
                }
              }
              else {
                iVar2 = -0x1e;
              }
            }
            else {
              iVar2 = -0x15;
            }
          }
        }
        else if (iVar2 == -0x191) {
          iVar2 = -0x15;
        }
      }
    }
    else {
      iVar2 = -6;
    }
  }
  return iVar2;
}

/* @k10d process_two_buffer_transfer @ 0x10540882
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 1210 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after run_seven_step_state_sequence_105406f4 0x105406f4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_driver.h"
int fatfs_rename(uint32_t param_1,uint32_t param_2)

{
  bool bVar1;
  uint *puVar2;
  void *pvVar3;
  int iVar4;
  /* stock keeps this mode in r11 and sets it only on the path that opens the entry (0x1c/0x1d/0x1e below). On
     the -0x1e error path (frame_.bStack_81 bit 0: read-only) it still passes r11 to the release call at (char*)LAB_10540d16 --
     the CALLER's leftover r11 (saved by stm1, never set here; the caller 0x1047fd1e does not set it either), a
     value C cannot reproduce. 0 makes the release take its default case. NOT proven equal to stock on that path. */
  ushort caller_r11 = 0;
  uint32_t *puVar5;
  /* stock frame offsets 0xd8..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_d8[1];
    uint uStack_d4;
    int iStack_d0;
    uint32_t uStack_cc;
    uint uStack_c8;
    uint32_t uStack_c4;
    uint16_t uStack_c0;
    uint16_t uStack_be;
    uint8_t pad_0_[6];
    uint8_t uStack_b6;
    byte bStack_b5;
    uint32_t uStack_b4;
    char acStack_b0[4];
    char acStack_ac[12];
    uint uStack_a0;
    int iStack_9c;
    uint32_t uStack_98;
    uint uStack_94;
    uint32_t uStack_90;
    uint16_t uStack_8c;
    uint16_t uStack_8a;
    ushort uStack_88;
    ushort uStack_86;
    ushort uStack_84;
    uint8_t uStack_82;
    byte bStack_81;
    uint32_t uStack_80;
    char acStack_7c[4];
    char acStack_78[12];
    int iStack_6c;
    int iStack_68;
    int iStack_64;
    uint8_t pad_1_[2];
    ushort uStack_5e;
    uint8_t pad_2_[2];
    short sStack_5a;
    uint8_t pad_3_[2];
    short sStack_56;
    uint8_t pad_4_[12];
    uint* puStack_48;
    uint* puStack_44;
    uint uStack_40;
    char* pcStack_3c;
    char* pcStack_38;
    uint uStack_34;
    int* piStack_30;
    int* piStack_2c;
    void* pvStack_28;
    void* pvStack_24;
    uint8_t pad_5_[2];
    ushort uStack_1e;
    uint8_t tail_[4];
  } frame_;
  puVar5 = (uint32_t *)frame_.auStack_d8;
  frame_.uStack_40 = 0;
  iVar4 = dispatch_parsed_string_result((char *)(param_1),(uint32_t *)(&frame_.pvStack_28),(int *)(&frame_.pcStack_3c));
  if (iVar4 != 0) {
    return iVar4;
  }
  iVar4 = dispatch_parsed_string_result((char *)(param_2),(uint32_t *)(&frame_.pvStack_24),(int *)(&frame_.pcStack_38));
  pvVar3 = frame_.pvStack_28;
  if (iVar4 != 0) {
    return iVar4;
  }
  if (frame_.pvStack_28 != frame_.pvStack_24) {
    return -0x16;
  }
  if (*(short *)(*(int *)((int)frame_.pvStack_28 + 100) + 0xe) != 0) {
    return -6;
  }
  if (*(int *)((int)frame_.pvStack_28 + 0x7c) == 1) {
    return -0x1e;
  }
  *(uint32_t *)((int)frame_.pvStack_28 + 0x78) = 0;
  *puVar5 = 0;
  iVar4 = resolve_file_path_and_read((int)pvVar3,(char *)(frame_.pcStack_3c),(int *)&frame_.uStack_34,(int *)&frame_.uStack_d4,(int *)*puVar5);
  if (iVar4 != 0) {
    if (iVar4 != -0x191) {
      return iVar4;
    }
    return -0x1f6;
  }
  frame_.puStack_48 = &frame_.uStack_34;
  iVar4 = process_0x20_byte_records((void *)(frame_.pvStack_28),(uint)(frame_.uStack_34),(uint *)(&frame_.uStack_d4));
  if (iVar4 != 0) {
    return iVar4;
  }
  if ((frame_.bStack_b5 & 1) != 0) {
    iVar4 = -0x1e;
    goto LAB_10540d26;
  }
  iVar4 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_28,(ushort)(0xc),(int *)&frame_.piStack_30,(void *)(&frame_.uStack_d4));
  if (iVar4 != 0) {
    return iVar4;
  }
  bVar1 = false;
  if ((frame_.bStack_b5 & 0x10) == 0) {
    iVar4 = validate_lens_fw_update_params((int)frame_.pvStack_28,(void *)(&frame_.uStack_d4));
    pvVar3 = frame_.pvStack_24;
    puVar2 = frame_.puStack_48;
    if (iVar4 != 0) goto LAB_10540d26;
    *puVar5 = 0;
    iVar4 = resolve_file_path_and_read((int)pvVar3,(char *)(frame_.pcStack_38),(int *)puVar2,(int *)&frame_.uStack_a0,(int *)*puVar5);
  }
  else {
    iVar4 = FUN_1053e6ee((int)frame_.pvStack_28, (int *)(&frame_.uStack_d4));
    pvVar3 = frame_.pvStack_24;
    puVar2 = frame_.puStack_48;
    if (iVar4 != 0) goto LAB_10540d26;
    *puVar5 = (uint32_t)&frame_.uStack_d4;
    iVar4 = resolve_file_path_and_read((int)pvVar3,(char *)(frame_.pcStack_38),(int *)puVar2,(int *)&frame_.uStack_a0,(int *)*puVar5);
  }
  if (iVar4 == -0x191) {
    iVar4 = -0x11;
  }
  else {
    if (iVar4 != 0) goto LAB_10540d26;
    iVar4 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_24), (uint)(frame_.uStack_34), (uint *)(&frame_.uStack_a0));
  }
  if (iVar4 == -0x11) {
    if ((frame_.bStack_81 & 0x10) == 0) {
      if (((frame_.bStack_b5 & 0x10) != 0) ||
         (iVar4 = validate_lens_fw_update_params((int)frame_.pvStack_24,(void *)(&frame_.uStack_a0)), iVar4 != 0)) goto LAB_10540d26;
      bVar1 = true;
    }
    else {
      if ((((frame_.bStack_b5 & 0x10) != 0) && (frame_.uStack_d4 == frame_.uStack_a0)) && (frame_.iStack_d0 == frame_.iStack_9c)) {
        iVar4 = -0x334;
        goto LAB_10540d26;
      }
      frame_.uStack_34 = frame_.uStack_94;
      frame_.uStack_98 = frame_.uStack_cc;
      frame_.uStack_80 = frame_.uStack_b4;
      strcpy(frame_.acStack_78,frame_.acStack_ac);
      strcpy(frame_.acStack_7c,frame_.acStack_b0);
      iVar4 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_24), (uint)(frame_.uStack_34), (uint *)(&frame_.uStack_a0));
      if (iVar4 != -0x11) goto joined_r0x10540b66;
      if ((frame_.bStack_81 & 0x10) != 0) {
        iVar4 = -0x15;
        goto LAB_10540d26;
      }
      if ((frame_.bStack_b5 & 0x10) != 0) goto LAB_10540d26;
      bVar1 = true;
    }
  }
  else {
joined_r0x10540b66:
    if (iVar4 != 0) goto LAB_10540d26;
  }
  if (bVar1) {
    if ((frame_.bStack_81 & 1) == 0) {
      frame_.uStack_40 = frame_.uStack_94;
      goto LAB_10540b8c;
    }
    iVar4 = -0x1e;
  }
  else {
LAB_10540b8c:
    if ((frame_.bStack_b5 & 0x10) == 0) {
      caller_r11 = 0x1d;
      if (!bVar1) {
        caller_r11 = 0x1c;
      }
    }
    else {
      caller_r11 = 0x1e;
    }
    frame_.puStack_44 = &frame_.uStack_a0;
    frame_.uStack_1e = caller_r11;
    iVar4 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,(ushort)(caller_r11),(int *)&frame_.piStack_2c,(void *)(frame_.puStack_44));
    if (iVar4 == 0) {
      frame_.bStack_81 = frame_.bStack_b5;
      frame_.uStack_8c = frame_.uStack_c0;
      frame_.uStack_8a = frame_.uStack_be;
      fatfs_get_rtc_timestamp((uint32_t)(&frame_.iStack_6c));
      frame_.uStack_86 = (ushort)(frame_.iStack_6c / 2) | (ushort)(frame_.iStack_68 << 5) | (ushort)(frame_.iStack_64 << 0xb);
      frame_.uStack_88 = (frame_.sStack_5a + 1) * 0x20 | frame_.uStack_5e | (frame_.sStack_56 + -0x50) * 0x200;
      frame_.uStack_82 = frame_.uStack_b6;
      frame_.uStack_90 = frame_.uStack_c4;
      frame_.uStack_94 = frame_.uStack_c8;
      frame_.uStack_84 = frame_.uStack_88;
      iVar4 = process_buffered_data_block((void *)(frame_.pvStack_24),(void *)(frame_.puStack_44));
      if (iVar4 == 0) {
        frame_.uStack_d4 = frame_.piStack_30[4];
        frame_.uStack_c8 = frame_.piStack_30[7];
        frame_.uStack_94 = frame_.piStack_2c[7];
        if (((frame_.bStack_b5 & 0x10) != 0) && (frame_.uStack_d4 != frame_.uStack_a0)) {
          if (frame_.uStack_a0 == *(uint *)((int)frame_.pvStack_24 + 0x28)) {
            iVar4 = send_two_word_command_pair((void *)(frame_.pvStack_28),(int)(frame_.uStack_c8),(uint)(0));
          }
          else {
            iVar4 = send_two_word_command_pair((void *)(frame_.pvStack_28),(int)(frame_.uStack_c8),(uint)(frame_.uStack_a0));
          }
          if ((iVar4 != 0) && (iVar4 != -0x390)) goto LAB_10540d16;
        }
        iVar4 = init_buffer_with_0xe5_padding((void *)(frame_.pvStack_28),(void *)(&frame_.uStack_d4));
        if (((iVar4 == 0) &&
            (((!bVar1 || (frame_.uStack_40 == 0)) ||
             (iVar4 = dispatch_lens_fw_update_step_1053d138((void *)(frame_.pvStack_24),(uint)(frame_.uStack_40),(uint)(*(uint32_t *)((int)frame_.pvStack_24 + 0x54)),(uint)(0)),
             iVar4 == 0)))) && (iVar4 = try_primary_then_fallback_loader((void *)(frame_.pvStack_24)), iVar4 == 0)) {
          iVar4 = decrement_lens_update_step((uint16_t)(frame_.uStack_1e),(int *)(frame_.piStack_2c));
          if (iVar4 == 0) {
            iVar4 = decrement_lens_update_step((uint16_t)(0xc),(int *)(frame_.piStack_30));
            return iVar4;
          }
          goto LAB_10540d26;
        }
      }
    }
  }
LAB_10540d16:
  decrement_lens_update_step((uint16_t)(caller_r11),(int *)(frame_.piStack_2c));
LAB_10540d26:
  decrement_lens_update_step((uint16_t)(0xc),(int *)(frame_.piStack_30));
  return iVar4;
}

/* @k10d write_buffer_to_device @ 0x10541016
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates a buffer size, opens a device handle, and writes the buffer data to it.
 * summary:
 *   Checks that param_2 is non-zero and <= 0x10000. Calls lookup_table_entry_by_match to
 *   obtain a handle, checks a status field at offset 0xe, then calls
 *   store_value_at_offset_0x70 to transfer param_2 bytes from param_1. Uses
 *   allocate_and_link_event_node_105382e4 and decrement_lens_update_step for resource
 *   setup/teardown. Returns 0 on success or negative error codes.
 * @end */
#include "funcs.h"

int fatfs_raw_set_cwd(void *param_1,uint param_2)

{
  int iVar1;
  /* stock frame offsets 0x18..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int* piStack_18;
    int iStack_14;
  } frame_;
  if ((param_2 == 0) || (0x10000 < param_2)) {
    iVar1 = -0x16;
  }
  else {
    iVar1 = lookup_table_entry_by_match(param_1,&frame_.iStack_14);
    if (iVar1 == 0) {
      if (*(short *)(*(int *)(frame_.iStack_14 + 100) + 0xe) == 0) {
        iVar1 = allocate_and_link_event_node_105382e4(frame_.iStack_14,0x17,(int *)&frame_.piStack_18,(void *)0x0);
        if (iVar1 == 0) {
          iVar1 = store_value_at_offset_0x70(frame_.iStack_14,param_2);
          if (iVar1 == 0) {
            iVar1 = decrement_lens_update_step(0x17,frame_.piStack_18);
          }
          else {
            decrement_lens_update_step(0x17,frame_.piStack_18);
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

/* @k10d set_lens_update_state @ 0x105410aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_buffer_to_device 0x10541016)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
/* WARNING: Removing unreachable block (ram,0x105410f0) */

int fatfs_raw_get_cwd(void *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int* piStack_14;
    int iStack_10;
    uint8_t tail_[4];
  } frame_;
  if ((param_2 == 1) || (param_2 == 0)) {
    iVar2 = lookup_table_entry_by_match(param_1,&frame_.iStack_10);
    if (iVar2 == 0) {
      if (*(short *)(*(int *)(frame_.iStack_10 + 100) + 0xe) == 0) {
        iVar2 = allocate_and_link_event_node_105382e4(frame_.iStack_10,0x17,(int *)&frame_.piStack_14,(void *)0x0);
        if (iVar2 == 0) {
          if (param_2 == 1) {
            if (*(int *)(frame_.iStack_10 + 0x78) == 0) {
              decrement_lens_update_step(0x17,frame_.piStack_14);
              return -0x334;
            }
            for (iVar2 = *(int *)(*(int *)(frame_.iStack_10 + 100) + 0x14); iVar2 != 0;
                iVar2 = *(int *)(iVar2 + 4)) {
              if (*(short *)(iVar2 + 0xe) != 0) {
                decrement_lens_update_step(0x17,frame_.piStack_14);
                return -0x334;
              }
            }
            uVar1 = 1;
          }
          else {
            uVar1 = 0;
          }
          *(uint32_t *)(frame_.iStack_10 + 0x7c) = uVar1;
          iVar2 = decrement_lens_update_step(0x17,frame_.piStack_14);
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

/* @k10d allocate_lens_fw_buffer_10541184 @ 0x10541184
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Allocates and zeroes a 4KB buffer for lens firmware update data after checking two
 *   preconditions.
 * summary:
 *   The function first calls init_lens_fw_buffer and allocate_lens_fw_update_buffer,
 *   proceeding only if both return 0. It then allocates 0x1000 bytes via fatfs_pool_alloc,
 *   storing the pointer in _DAT_8005b2b0. If allocation fails, it returns -0xc; otherwise,
 *   it calls fill_byte_array to initialize the buffer (likely zeroing it) and returns 0.
 *   This is part of the lens firmware update module.
 * @end */
#include "funcs.h"
#include "sdfs_driver.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int fatfs_mount(void)

{
  int iVar1;
  
  iVar1 = init_lens_fw_buffer();
  if ((iVar1 == 0) && (iVar1 = allocate_lens_fw_update_buffer(), iVar1 == 0)) {
    _DAT_8005b2b0/*SDRAM*/ = (void *)fatfs_pool_alloc((void *)0x1000);
    if (_DAT_8005b2b0/*SDRAM*/ == 0) {
      iVar1 = -0xc;
    }
    else {
      fill_byte_array(_DAT_8005b2b0/*SDRAM*/,0,0x1000);
    }
  }
  return iVar1;
}

/* @k10d process_buffer_with_status_check @ 0x105411e2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Processes data from a source into a destination buffer, gated by a status flag check.
 * summary:
 *   The function takes a source identifier (param_1) and a destination buffer (param_2). It
 *   calls dispatch_parsed_string_result to retrieve pointers and checks a short value at
 *   offset 0xe of a structure. If the check passes, it processes data via
 *   resolve_file_path_and_read and process_0x20_byte_records, then writes results to
 *   param_2+0x200 using copy_null_terminated_string. It updates specific fields at offsets
 *   0x20d-0x214 in the destination structure and calls decrement_lens_update_step to
 *   finalize. The module context suggests lens-related operations, but the specific
 *   'firmware' role is not verifiable from the code alone.
 * @end */
#include "funcs.h"

int fatfs_process_buffer_with_status_check(char *param_1,void *param_2)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  uint32_t *puVar4;
  /* stock frame offsets 0x5c..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_5c[1];
    uint8_t pad_0_[52];
    char* pcStack_24;
    uint uStack_20;
    int* piStack_1c;
    void* pvStack_18;
  } frame_;
  /* the directory entry the path lookup fills: ONE 0x34-byte object (stock r14-0x44) -- size +0x10,
   * date +0x14, time +0x16, attribute +0x1F, extension +0x24 (4), base name +0x28 (12) */
  uint32_t ent[0x34 / 4];
  puVar4 = (uint32_t *)frame_.auStack_5c;
  if (param_2 == 0) {
    iVar3 = -0x16;
  }
  else {
    iVar2 = dispatch_parsed_string_result(param_1, &frame_.pvStack_18, (int *)&frame_.pcStack_24);
    pvVar1 = frame_.pvStack_18;
    iVar3 = iVar2;
    if (iVar2 == 0) {
      if (*(short *)(*(int *)((int)frame_.pvStack_18 + 100) + 0xe) == 0) {
        *puVar4 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_24,(int *)&frame_.uStack_20,(int *)ent,
                             (int *)*puVar4);
        if (((iVar2 == -0x191) ||
            ((iVar3 = iVar2, iVar2 == 0 &&
             (iVar2 = process_0x20_byte_records(frame_.pvStack_18,frame_.uStack_20,ent), iVar3 = iVar2, iVar2 == 0))))
           && (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_18,0x10,(int *)&frame_.piStack_1c,ent),
              iVar3 = iVar2, iVar2 == 0)) {
          copy_null_terminated_string((char *)((int)param_2 + 0x200),(char *)ent + 0x28);
          if (*((char *)ent + 0x24) != '\0') {
            copy_string_to_buffer((char *)((int)param_2 + 0x200),&DAT_10621f9c);
            copy_string_to_buffer((char *)((int)param_2 + 0x200),(char *)ent + 0x24);
          }
          copy_null_terminated_string(param_2,(char *)((int)param_2 + 0x200));
          *(uint16_t *)((int)param_2 + 0x20e) = *(uint16_t *)((char *)ent + 0x14);
          *(uint16_t *)((int)param_2 + 0x210) = *(uint16_t *)((char *)ent + 0x16);
          *(uint8_t *)((int)param_2 + 0x20d) = *((uint8_t *)ent + 0x1f);
          *(uint32_t *)((int)param_2 + 0x214) = ent[0x10 / 4];
          iVar2 = decrement_lens_update_step(0x10,frame_.piStack_1c);
          iVar3 = iVar2;
        }
      }
      else {
        iVar3 = -6;
      }
    }
  }
  return iVar3;   /* stock returns 32-bit int status in r4 */
}

/* @k10d run_two_step_helper @ 0x1054143c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Calls a first helper with an input and stack slot, then calls a second helper with that
 *   slot if the first returns zero.
 * summary:
 *   The function invokes lookup_table_entry_by_match with param_1 and a local stack
 *   variable. If the return value is 0, it invokes start_update_if_flag_clear with the
 *   stack variable and returns that result; otherwise it returns the first helper's result.
 *   No strings or verified callee names in this function indicate a specific camera
 *   subsystem.
 * @end */
#include "funcs.h"

int fatfs_sync(void *param_1)

{
  int iVar1;
  uint32_t uStack_c;
  
  iVar1 = lookup_table_entry_by_match(param_1,&uStack_c);
  if (iVar1 == 0) {
    iVar1 = fatfs_start_update_if_flag_clear((void *)uStack_c);
  }
  return iVar1;
}

/* @k10d start_update_if_flag_clear @ 0x1054149a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Checks a status flag in the object and, if clear, runs a sequence of setup calls and
 *   sets a completion flag.
 * summary:
 *   Reads a short field at offset 0x64 of the object pointed to by param_1. If it is zero,
 *   it calls allocate_and_link_event_node_105382e4 with argument 3, then
 *   try_primary_then_fallback_loader. On success, it sets a flag at offset 0x78 to 1 and
 *   calls decrement_lens_update_step. If the initial flag is non-zero, it returns -6. The
 *   callees are unnamed, so the specific subsystem is not determinable from this function
 *   alone.
 * @end */
#include "funcs.h"

int fatfs_start_update_if_flag_clear(void *param_1)

{
  int iVar1;
  int *piStack_14;
  
  if (*(short *)(*(int *)((int)param_1 + 100) + 0xe) == 0) {
    iVar1 = allocate_and_link_event_node_105382e4((int)param_1,3,(int *)&piStack_14,(void *)0x0);
    if (iVar1 == 0) {
      iVar1 = try_primary_then_fallback_loader(param_1);
      if (iVar1 == 0) {
        *(uint32_t *)((int)param_1 + 0x78) = 1;
        iVar1 = decrement_lens_update_step(3,piStack_14);
      }
      else {
        decrement_lens_update_step(3,piStack_14);
      }
    }
  }
  else {
    iVar1 = -6;
  }
  return iVar1;
}

/* @k10d write_data_to_connected_device @ 0x10541a56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 1890 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_data_block_to_device 0x1054150a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "funcs.h"
#include "sdfs_node_pool.h"
#include "sdfs_driver.h"
/* WARNING: Instruction at (ram,0x10541c1c) overlaps instruction at (ram,0x10541c1a)
    */

int fatfs_write(uint32_t param_1,void *param_2,uint param_3,int *param_4)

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

/* @k10d transfer_data_blocks_with_checksum @ 0x10543f10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Iterates over data blocks, computes checksums, and transfers them via a communication
 *   channel with error recovery.
 * summary:
 *   Allocates a buffer via fatfs_pool_alloc and loops through param_3 blocks. For each, it
 *   calculates a checksum (unsigned_divide/10544c28), updates state via
 *   allocate_lens_fw_buffer_1053d612/dispatch_lens_fw_update_step_1053d1f0, and transfers
 *   data using compute_indexed_lookup_value. On failure, it attempts recovery by resetting
 *   state (dispatch_lens_fw_update_step_1053d138) and frees the buffer
 *   (fatfs_pool_free).
 * @end */
#include "funcs.h"
#include "sdfs_driver.h"
#include "runtime_lib_ops.h"

int fatfs_transfer_data_blocks_with_checksum(int param_1,uint param_2,uint param_3,void *param_4,int *param_5)

{
  struct {
    void * pvStack_58;
    uint uStack_54;
    int iStack_50;
  
  uint8_t tail_[16];
} _cfg_58;
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int aiStack_68 [2];
  struct {
    uint8_t auStack_60[4];
    int iStack_5c;
  
  uint8_t tail_[4];
} _cfg_60;
  struct {   /* stock SP-0x4c .. SP-0x34 (auStack_4c+3 is 3-word block desc) */
    uint auStack_4c[4];
    int iStack_3c;
    uint32_t uStack_38;
  
  uint8_t tail_[4];
} _cfg_4c;
  int iStack_34;
  uint uStack_30;
  int iStack_2c;
  uint uStack_28;
  uint uStack_24;
  
  _cfg_4c.auStack_4c[1] = 1;
  aiStack_68[1] = 1;
  iStack_34 = 0;
  iStack_2c = *(int *)(param_1 + 0x10);
  uVar2 = *(uint *)((int)param_4 + 0x10);
  _cfg_4c.auStack_4c[0] = param_2;
  _cfg_58.pvStack_58 = (void *)fatfs_pool_alloc((void *)(uVar2));
  iVar1 = 0;
  if (_cfg_58.pvStack_58 == 0) {
    iVar1 = -0xc;
  }
  else {
    uVar3 = 0;
    _cfg_58.iStack_50 = 0;
    _cfg_58.uStack_54 = uVar2;
    uStack_28 = uVar2;
    while (uVar2 = uStack_28, uVar3 < param_3) {
      uStack_30 = unsigned_divide(param_3 - uVar3,uStack_28);
      uVar2 = compute_modulo_10544c28(param_3 - uVar3,uVar2);
      if (uVar2 != 0) {
        uStack_30 = uStack_30 + 1;
      }
      iVar1 = allocate_lens_fw_buffer_1053d612(param_4,uStack_30,_cfg_4c.auStack_4c + 3);
      if (iVar1 < 0) break;
      _cfg_4c.uStack_38 = *(uint32_t *)((int)param_4 + 0x54);
      iVar1 = dispatch_lens_fw_update_step_1053d1f0((int)param_4,_cfg_4c.auStack_4c + 3);
      if (iVar1 < 0) break;
      if (uVar3 == 0) {
        *param_5 = _cfg_4c.auStack_4c[3];
      }
      if ((iStack_34 != 0) &&
         (iVar1 = dispatch_lens_update_step((int)param_4,iStack_34,_cfg_4c.auStack_4c[3]), iVar1 != 0)) break;
      aiStack_68[0] = _cfg_4c.auStack_4c[3];
      for (iVar4 = _cfg_4c.iStack_3c; 0 < iVar4; iVar4 = iVar4 + -1) {
        if ((_cfg_4c.auStack_4c[0] < 2) || (*(uint *)(param_1 + 0x4c) < _cfg_4c.auStack_4c[0])) {
          iVar1 = -0x390;
          goto code_r0x1054410e;
        }
        _cfg_4c.auStack_4c[2] = 0;
        iVar1 = transfer_buffer_in_chunks_10542f3a((int)(param_1), (uint *)(_cfg_4c.auStack_4c), (uint32_t *)(&_cfg_58.pvStack_58), (int *)(_cfg_60.auStack_60));
        if (iVar1 != 0) {
          if (iVar1 != -0x1f5) goto code_r0x1054410e;
          if (_cfg_60.iStack_5c == 0) {
            iVar1 = -0x390;
            goto code_r0x1054410e;
          }
          fill_byte_array((char *)((int)_cfg_58.pvStack_58 + _cfg_60.iStack_5c),0,uStack_28 - _cfg_60.iStack_5c);
        }
        iVar1 = rt_compute_indexed_lookup_value((int)param_4,(int)_cfg_58.pvStack_58,aiStack_68,&uStack_24);
        if (iVar1 != 0) {
          if ((iVar1 != -5) || (iVar1 = merge_lens_fw_block_entry(param_4,(int *)(_cfg_4c.auStack_4c + 3)), iVar1 != 0))
          goto code_r0x1054410e;
          _cfg_4c.iStack_3c = _cfg_4c.iStack_3c - iVar4;
          iVar1 = dispatch_lens_fw_update_step_1053d138(param_4,aiStack_68[0],*(uint32_t *)((int)param_4 + 0x54),0);
          if (iVar1 < 0) goto code_r0x1054410e;
          break;
        }
        aiStack_68[0] = aiStack_68[0] + 1;
        uVar3 = uVar3 + _cfg_60.iStack_5c;
        _cfg_58.iStack_50 = _cfg_58.iStack_50 + _cfg_60.iStack_5c;
        if (_cfg_58.iStack_50 == iStack_2c) {
          _cfg_58.iStack_50 = 0;
          _cfg_4c.auStack_4c[0] = _cfg_4c.auStack_4c[2];
        }
      }
      if (_cfg_4c.iStack_3c != 0) {
        iStack_34 = _cfg_4c.auStack_4c[3] + _cfg_4c.iStack_3c + -1;
      }
    }
code_r0x1054410e:
    fatfs_pool_free(_cfg_58.pvStack_58);
    if ((iVar1 != 0) && (*param_5 != 0)) {
      dispatch_lens_fw_update_step_1053d138(param_4,*param_5,*(uint32_t *)((int)param_4 + 0x54),0);
      *param_5 = 0;
    }
  }
  return iVar1;
}
