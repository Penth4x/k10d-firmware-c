/* @k10d run_lens_update_sequence_1053f8de @ 0x1053f8de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 470 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_lens_fw_update_offset 0x1053f70e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_driver.h"
int run_lens_update_sequence_1053f8de(uint32_t param_1, uint32_t param_x1)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  /* stock frame offsets 0x7c..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_7c[1];
    uint auStack_78[3];
    uint32_t uStack_6c;
    uint32_t uStack_68;
    ushort uStack_64;
    ushort uStack_62;
    ushort uStack_60;
    ushort uStack_5e;
    ushort uStack_5c;
    uint8_t uStack_5a;
    byte bStack_59;
    uint8_t pad_0_[20];
    int iStack_44;
    int iStack_40;
    int iStack_3c;
    uint8_t pad_1_[2];
    ushort uStack_36;
    uint8_t pad_2_[2];
    short sStack_32;
    uint8_t pad_3_[2];
    short sStack_2e;
    uint8_t pad_4_[12];
    char* pcStack_20;
    int* piStack_1c;
    int iStack_18;
    void* pvStack_14;
  } frame_;
  piVar5 = (int *)frame_.auStack_7c;
  iVar2 = dispatch_parsed_string_result((char *)param_1,(uint32_t *)&frame_.pvStack_14,(int *)&frame_.pcStack_20);
  pvVar1 = frame_.pvStack_14;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_14 + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_14 + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_14 + 0x78) = 0;
        *piVar5 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_20,&frame_.iStack_18,(int *)frame_.auStack_78,(int *)*piVar5);
        if (iVar2 == 0) {
          iVar2 = process_32_byte_record_stream_10539f70((void *)(frame_.pvStack_14), (uint)(frame_.iStack_18), (uint *)(frame_.auStack_78));
          if ((iVar2 == 0) &&
             (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_14,0x13,(int *)&frame_.piStack_1c,frame_.auStack_78), iVar2 == 0))
          {
            frame_.bStack_59 = frame_.bStack_59 | 0x10;
            fatfs_get_rtc_timestamp((uint32_t)&frame_.iStack_44);
            pvVar1 = frame_.pvStack_14;
            frame_.uStack_62 = (ushort)(frame_.iStack_44 / 2) | (ushort)(frame_.iStack_40 << 5) |
                        (ushort)(frame_.iStack_3c << 0xb);
            uVar4 = (uint)frame_.uStack_62;
            frame_.uStack_64 = (frame_.sStack_32 + 1) * 0x20 | frame_.uStack_36 | (frame_.sStack_2e + -0x50) * 0x200;
            frame_.uStack_5a = 0;
            uVar3 = (uint)frame_.uStack_64;
            frame_.uStack_68 = 0;
            frame_.uStack_60 = frame_.uStack_64;
            frame_.uStack_5e = frame_.uStack_62;
            frame_.uStack_5c = frame_.uStack_64;
            *piVar5 = (int)&frame_.uStack_6c;
            iVar2 = send_lens_command_block(pvVar1,uVar3,uVar4,frame_.auStack_78[0],(uint *)*piVar5);
            if (iVar2 == 0) {
              iVar2 = process_buffered_data_block(frame_.pvStack_14,frame_.auStack_78);
              if (iVar2 == 0) {
                iVar2 = decrement_lens_update_step(0x13,frame_.piStack_1c);
                if (iVar2 == 0) {
                  iVar2 = try_primary_then_fallback_loader(frame_.pvStack_14);
                }
                else {
                  try_primary_then_fallback_loader(frame_.pvStack_14);
                }
              }
              else {
                dispatch_lens_fw_update_step_1053d138(frame_.pvStack_14,frame_.uStack_6c,*(uint32_t *)((int)frame_.pvStack_14 + 0x54),0);
                decrement_lens_update_step(0x13,frame_.piStack_1c);
                try_primary_then_fallback_loader(frame_.pvStack_14);
              }
            }
            else {
              decrement_lens_update_step(0x13,frame_.piStack_1c);
              try_primary_then_fallback_loader(frame_.pvStack_14);
            }
          }
        }
        else if (iVar2 == -0x191) {
          iVar2 = -0x11;
        }
      }
    }
    else {
      iVar2 = -6;
    }
  }
  return iVar2;
}
