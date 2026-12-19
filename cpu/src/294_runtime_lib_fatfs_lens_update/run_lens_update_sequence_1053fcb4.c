/* @k10d run_lens_update_sequence_1053fcb4 @ 0x1053fcb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 270 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after send_lens_command_block 0x1053fab4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x1053fdc0) overlaps instruction at (ram,0x1053fdbe)
    */

int run_lens_update_sequence_1053fcb4(uint32_t param_1,uint param_2,uint param_3)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  uintptr_t sp;
  uint32_t *puVar6;
  /* stock frame offsets 0xc4..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_c4[1];
    uint auStack_c0[3];
    uint uStack_b4;
    int iStack_b0;
    ushort uStack_ac;
    ushort uStack_aa;
    ushort uStack_a8;
    ushort uStack_a6;
    ushort uStack_a4;
    uint8_t pad_0_[1];
    uint8_t uStack_a1;
    uint8_t pad_1_[20];
    int* piStack_8c;
    ushort uStack_88;
    uint16_t uStack_86;
    uint32_t uStack_84;
    ushort uStack_80;
    ushort uStack_7e;
    int iStack_7c;
    uint uStack_78;
    uint uStack_74;
    int iStack_70;
    uint uStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    void* pvStack_60;
    uint32_t uStack_5c;
    int iStack_58;
    int iStack_54;
    int iStack_50;
    uint8_t pad_2_[2];
    ushort uStack_4a;
    uint8_t pad_3_[2];
    short sStack_46;
    uint8_t pad_4_[2];
    short sStack_42;
    uint8_t pad_5_[12];
    uint uStack_34;
    int iStack_30;
    char* pcStack_2c;
    uint uStack_28;
    void* pvStack_24;
    uint uStack_20;
    uint8_t tail_[4];
  } frame_;
  puVar6 = (uint32_t *)frame_.auStack_c4;
  if ((param_2 & 0xfffffcf4) == 0) {
    if ((((param_2 & 1) == 0) && ((param_2 & 2) == 0)) && (param_2 != 0)) {
      iVar2 = -0x16;
    }
    else {
      frame_.uStack_34 = param_2 & 0x100;
      if ((frame_.uStack_34 == 0) || ((param_3 & 0xffd9) == 0)) {
        iVar2 = dispatch_parsed_string_result((char *)param_1, &frame_.pvStack_24, (int *)&frame_.pcStack_2c);
        pvVar1 = frame_.pvStack_24;
        if (iVar2 == 0) {
          if (*(short *)(*(int *)((int)frame_.pvStack_24 + 100) + 0xe) == 0) {
            if ((param_2 == 0) || (*(int *)((int)frame_.pvStack_24 + 0x7c) != 1)) {
              if (param_2 == 0) {
                uVar5 = 6;
              }
              else {
                uVar5 = 7;
              }
              *puVar6 = 0;
              iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_2c,(int *)&frame_.uStack_28,(int *)frame_.auStack_c0,
                                   (int *)*puVar6);
              if (iVar2 == 0) {
                if (frame_.uStack_34 == 0) {
                  iVar2 = process_0x20_byte_records(frame_.pvStack_24,frame_.uStack_28,frame_.auStack_c0);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  iVar2 = check_lens_update_status(frame_.pvStack_24,frame_.auStack_c0,param_2);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,uVar5,(int *)&frame_.piStack_8c,frame_.auStack_c0);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  if (((param_2 & 0x200) != 0) &&
                     (iVar2 = init_param_struct_and_dispatch_1054019a((int)frame_.pvStack_24,frame_.auStack_c0), iVar2 != 0)) {
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return iVar2;
                  }
                }
                else {
                  iVar2 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_24), (uint)(frame_.uStack_28), (uint *)(frame_.auStack_c0));
                  if (iVar2 == -0x11) {
                    iVar2 = check_lens_update_status(frame_.pvStack_24,frame_.auStack_c0,param_2);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,uVar5,(int *)&frame_.piStack_8c,frame_.auStack_c0);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    if (((param_2 & 0x200) != 0) &&
                       (iVar2 = init_param_struct_and_dispatch_1054019a((int)frame_.pvStack_24,frame_.auStack_c0), iVar2 != 0))
                    {
                      decrement_lens_update_step(uVar5,frame_.piStack_8c);
                      return iVar2;
                    }
                  }
                  else {
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    frame_.uStack_a1 = (uint8_t)param_3;
                    frame_.iStack_b0 = 0;
                    frame_.uStack_b4 = 0;
                    call_single_helper_1047f97e((uint32_t)&frame_.iStack_58);
                    frame_.uStack_aa = (ushort)(frame_.iStack_58 / 2) | (ushort)(frame_.iStack_54 << 5) |
                                (ushort)(frame_.iStack_50 << 0xb);
                    frame_.uStack_ac = (frame_.sStack_46 + 1) * 0x20 | frame_.uStack_4a | (frame_.sStack_42 + -0x50) * 0x200;
                    frame_.uStack_a8 = frame_.uStack_ac;
                    frame_.uStack_a6 = frame_.uStack_aa;
                    frame_.uStack_a4 = frame_.uStack_ac;
                    iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_24,uVar5,(int *)&frame_.piStack_8c,frame_.auStack_c0);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    *(uint32_t *)((int)frame_.pvStack_24 + 0x78) = 0;
                    iVar2 = process_buffered_data_block(frame_.pvStack_24,frame_.auStack_c0);
                    if (iVar2 != 0) {
                      decrement_lens_update_step(uVar5,frame_.piStack_8c);
                      return iVar2;
                    }
                  }
                }
                frame_.uStack_84 = 1;
                frame_.uStack_80 = frame_.uStack_ac;
                frame_.uStack_86 = (uint16_t)param_2;
                frame_.uStack_7e = frame_.uStack_aa;
                frame_.iStack_7c = frame_.iStack_b0;
                frame_.uStack_78 = frame_.uStack_b4;
                frame_.uStack_74 = 0;
                frame_.uStack_64 = 0;
                frame_.pvStack_60 = (void *)0x0;
                frame_.uStack_5c = 0;
                frame_.uStack_88 = uVar5;
                if (frame_.iStack_b0 != 0) {
                  if (param_2 == 0) {
                    iVar2 = read_data_into_buffer((int)(frame_.pvStack_24), (int)(&frame_.piStack_8c));
                  }
                  else {
                    uVar3 = unsigned_divide(frame_.iStack_b0 - 1,*(uint *)((int)frame_.pvStack_24 + 0x10));
                    iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_24,frame_.uStack_b4,uVar3,&frame_.uStack_74);
                  }
                  if (iVar2 != 0) {
                    if (iVar2 == -0x1f5) {
                      iVar2 = -0x390;
                    }
                    release_heap_block_1047f9bc(frame_.pvStack_60);
                    frame_.pvStack_60 = (void *)0x0;
                    try_primary_then_fallback_loader(frame_.pvStack_24);
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return iVar2;
                  }
                  iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)frame_.pvStack_24,frame_.uStack_74,1,&frame_.uStack_20);
                  if (iVar2 != 0) {
                    release_heap_block_1047f9bc(frame_.pvStack_60);
                    frame_.pvStack_60 = (void *)0x0;
                    try_primary_then_fallback_loader(frame_.pvStack_24);
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return iVar2;
                  }
                  if (frame_.uStack_20 <= *(uint *)((int)frame_.pvStack_24 + 0x50)) {
                    release_heap_block_1047f9bc(frame_.pvStack_60);
                    frame_.pvStack_60 = (void *)0x0;
                    try_primary_then_fallback_loader(frame_.pvStack_24);
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    return -0x390;
                  }
                }
                if ((param_2 & 8) == 0) {
                  frame_.iStack_70 = 0;
                  frame_.uStack_6c = frame_.uStack_b4;
                }
                else {
                  frame_.iStack_70 = frame_.iStack_b0;
                  frame_.uStack_6c = frame_.uStack_74;
                }
                frame_.uStack_68 = 0;
                iVar4 = allocate_and_link_lens_fw_record((int)(frame_.pvStack_24), (int *)(&frame_.piStack_8c), (uint *)(&frame_.iStack_30));
                if (iVar4 == 0) {
                  if (((param_2 & 0x200) == 0) || (iVar4 = try_primary_then_fallback_loader(frame_.pvStack_24), iVar4 == 0)) {
                    iVar2 = frame_.iStack_30;
                    if (iVar4 < 0) {
                      remove_lens_fw_update_node((uint32_t)(frame_.iStack_30));
                      decrement_lens_update_step(uVar5,frame_.piStack_8c);
                      iVar2 = iVar4;
                    }
                  }
                  else {
                    remove_lens_fw_update_node((uint32_t)(frame_.iStack_30));
                    decrement_lens_update_step(uVar5,frame_.piStack_8c);
                    iVar2 = iVar4;
                  }
                }
                else {
                  release_heap_block_1047f9bc(frame_.pvStack_60);
                  frame_.pvStack_60 = (void *)0x0;
                  try_primary_then_fallback_loader(frame_.pvStack_24);
                  decrement_lens_update_step(uVar5,frame_.piStack_8c);
                  iVar2 = iVar4;
                }
              }
              else if (iVar2 == -0x191) {
                iVar2 = -0x15;
              }
            }
            else {
              iVar2 = -0x1e;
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
    }
  }
  else {
    iVar2 = -0x16;
  }
  return iVar2;
}
