/* @k10d process_two_buffer_transfer @ 0x10540882
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 1210 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after run_seven_step_state_sequence_105406f4 0x105406f4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
int process_two_buffer_transfer(uint32_t param_1,uint32_t param_2)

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
