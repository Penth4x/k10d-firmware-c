/* @k10d process_two_object_transfer @ 0x10543b54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 956 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after check_lens_fw_update_ready 0x10543aec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_node_ops.h"
#include "sdfs_driver.h"
#include "fatfs_block_io.h"
/* WARNING: Instruction at (ram,0x10543da0) overlaps instruction at (ram,0x10543d9e)
    */

int process_two_object_transfer(uint32_t param_1,uint32_t param_2)

{
  bool bVar1;
  uint uVar2;
  uint *puVar3;
  void *pvVar4;
  int iVar5;
  int *piVar6;
  /* stock frame offsets 0xd4..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_d4[1];
    uint auStack_d0[2];
    uint32_t uStack_c8;
    uint uStack_c4;
    uint uStack_c0;
    uint16_t uStack_bc;
    uint16_t uStack_ba;
    uint8_t pad_0_[6];
    uint8_t uStack_b2;
    byte bStack_b1;
    uint32_t uStack_b0;
    char acStack_ac[4];
    char acStack_a8[12];
    int aiStack_9c[2];
    uint32_t uStack_94;
    uint uStack_90;
    uint uStack_8c;
    uint16_t uStack_88;
    uint16_t uStack_86;
    ushort uStack_84;
    ushort uStack_82;
    ushort uStack_80;
    uint8_t uStack_7e;
    byte bStack_7d;
    uint32_t uStack_7c;
    char acStack_78[4];
    char acStack_74[12];
    int iStack_68;
    int iStack_64;
    int iStack_60;
    uint8_t pad_1_[2];
    ushort uStack_5a;
    uint8_t pad_2_[2];
    short sStack_56;
    uint8_t pad_3_[2];
    short sStack_52;
    uint8_t pad_4_[12];
    uint* puStack_44;
    uint uStack_40;
    char* pcStack_3c;
    char* pcStack_38;
    uint uStack_34;
    uint uStack_30;
    void* pvStack_2c;
    void* pvStack_28;
    int* piStack_24;
    int* piStack_20;
    uint8_t tail_[4];
  } frame_;
  piVar6 = (int *)frame_.auStack_d4;
  frame_.uStack_34 = 0;
  iVar5 = dispatch_parsed_string_result((char *)(param_1),(uint32_t *)(&frame_.pvStack_2c),(int *)(&frame_.pcStack_3c));
  bVar1 = false;
  if (iVar5 != 0) {
    return iVar5;
  }
  if (*(short *)(*(int *)((int)frame_.pvStack_2c + 100) + 0xe) != 0) {
    return -6;
  }
  iVar5 = dispatch_parsed_string_result((char *)(param_2),(uint32_t *)(&frame_.pvStack_28),(int *)(&frame_.pcStack_38));
  pvVar4 = frame_.pvStack_2c;
  if (iVar5 != 0) {
    return iVar5;
  }
  if (*(short *)(*(int *)((int)frame_.pvStack_28 + 100) + 0xe) != 0) {
    return -6;
  }
  if (*(int *)((int)frame_.pvStack_28 + 0x7c) == 1) {
    return -0x1e;
  }
  *(uint32_t *)((int)frame_.pvStack_28 + 0x78) = 0;
  *piVar6 = 0;
  iVar5 = resolve_file_path_and_read((int)pvVar4,(char *)(frame_.pcStack_3c),(int *)&frame_.uStack_30,(int *)frame_.auStack_d0,(int *)*piVar6);
  if (iVar5 != 0) {
    if (iVar5 != -0x191) {
      return iVar5;
    }
    return -0x15;
  }
  frame_.puStack_44 = &frame_.uStack_30;
  iVar5 = process_0x20_byte_records((void *)(frame_.pvStack_2c),(uint)(frame_.uStack_30),(uint *)(frame_.auStack_d0));
  if (iVar5 != 0) {
    return iVar5;
  }
  if ((frame_.bStack_b1 & 0x10) != 0) {
    iVar5 = -0x15;
    goto LAB_10543efa;
  }
  iVar5 = validate_lens_fw_update_params((int)frame_.pvStack_2c,(void *)(frame_.auStack_d0));
  if (iVar5 != 0) goto LAB_10543efa;
  iVar5 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_2c,(ushort)(9),(int *)&frame_.piStack_24,(void *)(frame_.auStack_d0));
  pvVar4 = frame_.pvStack_28;
  puVar3 = frame_.puStack_44;
  if (iVar5 != 0) {
    return iVar5;
  }
  *piVar6 = 0;
  iVar5 = resolve_file_path_and_read((int)pvVar4,(char *)(frame_.pcStack_38),(int *)puVar3,(int *)(frame_.aiStack_9c),(int *)*piVar6);
  if (iVar5 == -0x191) {
    iVar5 = -0x11;
  }
  else {
    if (iVar5 != 0) goto LAB_10543efa;
    iVar5 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_28), (uint)(frame_.uStack_30), (uint *)(frame_.aiStack_9c));
  }
  if (iVar5 == -0x11) {
    if ((frame_.bStack_7d & 0x10) == 0) {
      iVar5 = validate_lens_fw_update_params((int)frame_.pvStack_28,(void *)(frame_.aiStack_9c));
      if (iVar5 != 0) goto LAB_10543efa;
      bVar1 = true;
    }
    else {
      frame_.uStack_30 = frame_.uStack_90;
      frame_.uStack_94 = frame_.uStack_c8;
      frame_.uStack_7c = frame_.uStack_b0;
      strcpy(frame_.acStack_74,frame_.acStack_a8);
      strcpy(frame_.acStack_78,frame_.acStack_ac);
      iVar5 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_28), (uint)(frame_.uStack_30), (uint *)(frame_.aiStack_9c));
      if (iVar5 != -0x11) goto joined_r0x10543da6;
      if ((frame_.bStack_7d & 0x10) != 0) {
        iVar5 = -0x15;
        goto LAB_10543efa;
      }
      bVar1 = true;
    }
  }
  else {
joined_r0x10543da6:
    if (iVar5 != 0) goto LAB_10543efa;
  }
  iVar5 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_28,(ushort)(0x18),(int *)&frame_.piStack_20,(void *)(frame_.aiStack_9c));
  pvVar4 = frame_.pvStack_28;
  uVar2 = frame_.uStack_c0;
  if (iVar5 != 0) goto LAB_10543efa;
  if ((bVar1) && ((frame_.bStack_7d & 1) != 0)) {
    iVar5 = -0x1e;
  }
  else {
    if (frame_.uStack_c0 != 0) {
      *piVar6 = (int)&frame_.uStack_34;
      iVar5 = fatfs_transfer_data_blocks_with_checksum((int)frame_.pvStack_2c,(uint)(frame_.uStack_c4),(uint)(uVar2),(void *)(pvVar4),(int *)*piVar6);
      if ((iVar5 != 0) || (iVar5 = lens_fw_update_step_1053db22((int)(frame_.pvStack_28)), iVar5 != 0)) goto LAB_10543eee;
    }
    frame_.uStack_40 = frame_.uStack_90;
    frame_.bStack_7d = frame_.bStack_b1;
    frame_.uStack_88 = frame_.uStack_bc;
    frame_.uStack_86 = frame_.uStack_ba;
    fatfs_get_rtc_timestamp((uint32_t)(&frame_.iStack_68));
    frame_.uStack_82 = (ushort)(frame_.iStack_68 / 2) | (ushort)(frame_.iStack_64 << 5) | (ushort)(frame_.iStack_60 << 0xb);
    frame_.uStack_84 = (frame_.sStack_56 + 1) * 0x20 | frame_.uStack_5a | (frame_.sStack_52 + -0x50) * 0x200;
    frame_.uStack_7e = frame_.uStack_b2;
    frame_.uStack_8c = frame_.uStack_c0;
    frame_.uStack_90 = frame_.uStack_34;
    frame_.uStack_80 = frame_.uStack_84;
    iVar5 = process_buffered_data_block((void *)(frame_.pvStack_28),(void *)(frame_.aiStack_9c));
    if (((iVar5 == 0) &&
        (((!bVar1 || (frame_.uStack_40 == 0)) ||
         (iVar5 = dispatch_lens_fw_update_step_1053d138((void *)(frame_.pvStack_28),(uint)(frame_.uStack_40),(uint)(*(uint32_t *)((int)frame_.pvStack_28 + 0x54)),(uint)(0)),
         iVar5 == 0)))) && (iVar5 = try_primary_then_fallback_loader((void *)(frame_.pvStack_28)), iVar5 == 0)) {
      iVar5 = decrement_lens_update_step((uint16_t)(0x18),(int *)(frame_.piStack_20));
      if (iVar5 == 0) {
        iVar5 = decrement_lens_update_step((uint16_t)(9),(int *)(frame_.piStack_24));
        return iVar5;
      }
      goto LAB_10543efa;
    }
  }
LAB_10543eee:
  decrement_lens_update_step((uint16_t)(0x18),(int *)(frame_.piStack_20));
LAB_10543efa:
  decrement_lens_update_step((uint16_t)(9),(int *)(frame_.piStack_24));
  return iVar5;
}
