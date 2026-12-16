/* @k10d process_sensor_readout_request_104e6a1c @ 0x104e6a1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 358 bytes)
 * unit: 253_factory_screen_manager (address-natural: after check_object_state_flags_104e6974 0x104e6974)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x104e6b80) overlaps instruction at (ram,0x104e6b7e)
    */

int process_sensor_readout_request_104e6a1c(uint32_t param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  ushort uVar5;
  uintptr_t sp;
  /* stock frame offsets 0x2cc..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_2cc;
    int iStack_2c8;
    uint8_t pad_0_[4];
    uint uStack_2c0;
    int iStack_2bc;
    uint16_t uStack_2b8;
    uint16_t uStack_2b6;
    uint8_t pad_1_[548];
    int* piStack_90;
    ushort uStack_8c;
    uint16_t uStack_8a;
    uint32_t uStack_88;
    uint16_t uStack_84;
    uint16_t uStack_82;
    int iStack_80;
    uint uStack_7c;
    uint uStack_78;
    int iStack_74;
    uint uStack_70;
    uint32_t uStack_6c;
    uint32_t uStack_68;
    void* pvStack_64;
    uint32_t uStack_60;
    int iStack_5c;
    int iStack_58;
    uint32_t uStack_54;
    uint8_t auStack_50[32];
    uint8_t* puStack_30;
    int* piStack_2c;
    uint uStack_28;
    int iStack_24;
    int* piStack_20;
    uint uStack_1c;
  } frame_;
  if ((param_2 & 0xfffffcf4) == 0) {
    if ((((param_2 & 1) == 0) && ((param_2 & 2) == 0)) && (param_2 != 0)) {
      iVar1 = -0x16;
    }
    else if ((param_2 & 0x100) == 0) {
      iVar1 = get_lens_fw_update_offset((uint32_t)(param_1), (int *)(&frame_.piStack_20));
      if (iVar1 == 0) {
        if (*(int *)(*frame_.piStack_20 + 8) == 1) {
          pvVar4 = *(void **)(*frame_.piStack_20 + 0xc);
          if (*(short *)(*(int *)((int)pvVar4 + 100) + 0xe) == 0) {
            if ((param_2 == 0) || (*(int *)((int)pvVar4 + 0x7c) != 1)) {
              uVar5 = 6;
              if (param_2 != 0) {
                uVar5 = 7;
              }
              if ((uint)frame_.piStack_20[9] < 2) {
                iVar1 = -0x334;
              }
              else {
                frame_.iStack_5c = frame_.piStack_20[8];
                frame_.iStack_58 = frame_.piStack_20[9] + -1;
                frame_.uStack_54 = 1;
                frame_.puStack_30 = frame_.auStack_50;
                iVar1 = dispatch_param2_command((int)pvVar4,&frame_.iStack_5c,frame_.puStack_30);
                if (iVar1 == 0) {
                  frame_.piStack_2c = &frame_.iStack_2cc;
                  swap_lens_info_fields(frame_.puStack_30,1,frame_.piStack_2c);
                  frame_.iStack_2cc = frame_.piStack_20[5];
                  frame_.iStack_2c8 = frame_.piStack_20[7] + -1;
                  iVar1 = check_flag_and_dispatch_104e6dd0(pvVar4,frame_.piStack_2c,param_2);
                  if ((iVar1 == 0) &&
                     (iVar1 = allocate_and_link_event_node_105382e4((int)pvVar4,uVar5,(int *)&frame_.piStack_90,frame_.piStack_2c),
                     iVar1 == 0)) {
                    frame_.uStack_28 = param_2 & 0x200;
                    if ((frame_.uStack_28 == 0) ||
                       (iVar1 = init_struct_and_dispatch((int)pvVar4,frame_.piStack_2c), iVar1 == 0)) {
                      frame_.uStack_88 = 1;
                      frame_.uStack_8a = (uint16_t)param_2;
                      frame_.uStack_84 = frame_.uStack_2b8;
                      frame_.uStack_82 = frame_.uStack_2b6;
                      frame_.iStack_80 = frame_.iStack_2bc;
                      frame_.uStack_7c = frame_.uStack_2c0;
                      frame_.uStack_78 = 0;
                      frame_.uStack_68 = 0;
                      frame_.pvStack_64 = (void *)0x0;
                      frame_.uStack_60 = 0;
                      frame_.uStack_8c = uVar5;
                      if (frame_.iStack_2bc != 0) {
                        if (param_2 == 0) {
                          iVar1 = read_data_into_buffer((int)(pvVar4), (int)(&frame_.piStack_90));
                        }
                        else {
                          uVar2 = unsigned_divide(frame_.iStack_2bc - 1,*(uint *)((int)pvVar4 + 0x10));
                          iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar4,frame_.uStack_2c0,uVar2,&frame_.uStack_78);
                        }
                        if (iVar1 != 0) {
                          if (iVar1 == -0x1f5) {
                            iVar1 = -0x390;
                          }
                          release_heap_block_1047f9bc(frame_.pvStack_64);
                          frame_.pvStack_64 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          return iVar1;
                        }
                        iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar4,frame_.uStack_78,1,&frame_.uStack_1c);
                        if (iVar1 != 0) {
                          release_heap_block_1047f9bc(frame_.pvStack_64);
                          frame_.pvStack_64 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          return iVar1;
                        }
                        if (frame_.uStack_1c <= *(uint *)((int)pvVar4 + 0x50)) {
                          release_heap_block_1047f9bc(frame_.pvStack_64);
                          frame_.pvStack_64 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          return -0x390;
                        }
                      }
                      if ((param_2 & 8) == 0) {
                        frame_.iStack_74 = 0;
                        frame_.uStack_70 = frame_.uStack_2c0;
                      }
                      else {
                        frame_.iStack_74 = frame_.iStack_2bc;
                        frame_.uStack_70 = frame_.uStack_78;
                      }
                      frame_.uStack_6c = 0;
                      iVar3 = allocate_and_link_lens_fw_record((int)(pvVar4), (int *)(&frame_.piStack_90), (uint *)(&frame_.iStack_24));
                      if (iVar3 == 0) {
                        if ((frame_.uStack_28 == 0) || (iVar3 = try_primary_then_fallback_loader(pvVar4), iVar3 == 0)) {
                          iVar1 = frame_.iStack_24;
                          if (iVar3 < 0) {
                            remove_lens_fw_update_node((uint32_t)(frame_.iStack_24));
                            decrement_lens_update_step(uVar5,frame_.piStack_90);
                            iVar1 = iVar3;
                          }
                        }
                        else {
                          remove_lens_fw_update_node((uint32_t)(frame_.iStack_24));
                          decrement_lens_update_step(uVar5,frame_.piStack_90);
                          iVar1 = iVar3;
                        }
                      }
                      else {
                        release_heap_block_1047f9bc(frame_.pvStack_64);
                        frame_.pvStack_64 = (void *)0x0;
                        try_primary_then_fallback_loader(pvVar4);
                        decrement_lens_update_step(uVar5,frame_.piStack_90);
                        iVar1 = iVar3;
                      }
                    }
                    else {
                      decrement_lens_update_step(uVar5,frame_.piStack_90);
                    }
                  }
                }
              }
            }
            else {
              iVar1 = -0x1e;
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
    else {
      iVar1 = -0x16;
    }
  }
  else {
    iVar1 = -0x16;
  }
  return iVar1;
}
