/* @k10d run_lens_update_sequence_1053fcb8 @ 0x1053fcb8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates flags and executes a multi-stage lens communication sequence with error
 *   cleanup.
 * summary:
 *   Checks param_2 against a bitmask (0xfffffcf4) and initializes a context object via
 *   dispatch_parsed_string_result. It branches based on flag bits (0x100, 0x200, 8) to call
 *   different helper functions (process_0x20_byte_records, resolve_file_path_and_read,
 *   process_buffered_data_block) and performs data transfers via
 *   dispatch_lens_fw_update_step_1053d2bc. On failure, it releases resources using
 *   try_primary_then_fallback_loader and decrement_lens_update_step before returning the
 *   error code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x1053fdc0) overlaps instruction at (ram,0x1053fdbe)
    */

int run_lens_update_sequence_1053fcb8(char *param_1,uint param_2)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  uintptr_t sp;
  uint32_t *puVar6;
  ushort in_stack_00000012;
  uint8_t auStack_b0 [4];
  struct {   /* stock frame layout: SP-0xac .. SP-0x8c (0x20 bytes) */
    uint auStack_ac[3];  /* +0x00 */
    uint uStack_a0;  /* +0x0c */
    int iStack_9c;  /* +0x10 */
    ushort uStack_98;  /* +0x14 */
    ushort uStack_96;  /* +0x16 */
    ushort uStack_94;  /* +0x18 */
    ushort uStack_92;  /* +0x1a */
    ushort uStack_90;  /* +0x1c */
    uint8_t _pad_1e[1];  /* +0x1e */
    uint8_t uStack_8d;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_ac;
  struct {   /* stock frame layout: the callee reads past piStack_78 */
    int * piStack_78;
    ushort uStack_74;
    uint16_t uStack_72;
    uint32_t uStack_70;
    ushort uStack_6c;
    ushort uStack_6a;
    int iStack_68;
    uint uStack_64;
    uint32_t auStack_60[5];
  } _cfg_78;
  struct {   /* stock frame layout: the callee reads past pvStack_4c; auStack_44 is 6-int tm */
    void * pvStack_4c;
    uint32_t uStack_48;
    int auStack_44[6];
  } _cfg_4c;
  uint uStack_20;
  int iStack_1c;
  char *pcStack_18;
  uint uStack_14;
  void *pvStack_10;
  uint uStack_c;
  
  puVar6 = (uint32_t *)auStack_b0;
  if ((param_2 & 0xfffffcf4) == 0) {
    if ((((param_2 & 1) == 0) && ((param_2 & 2) == 0)) && (param_2 != 0)) {
      iVar2 = -0x16;
    }
    else {
      uStack_20 = param_2 & 0x100;
      if ((uStack_20 == 0) || ((in_stack_00000012 & 0xffd9) == 0)) {
        iVar2 = dispatch_parsed_string_result(param_1,&pvStack_10,&pcStack_18);
        pvVar1 = pvStack_10;
        if (iVar2 == 0) {
          if (*(short *)(*(int *)((int)pvStack_10 + 100) + 0xe) == 0) {
            if ((param_2 == 0) || (*(int *)((int)pvStack_10 + 0x7c) != 1)) {
              if (param_2 == 0) {
                uVar5 = 6;
              }
              else {
                uVar5 = 7;
              }
              *puVar6 = 0;
              iVar2 = resolve_file_path_and_read((int)pvVar1,pcStack_18,(int *)&uStack_14,(int *)_cfg_ac.auStack_ac,
                                   (int *)*puVar6);
              if (iVar2 == 0) {
                if (uStack_20 == 0) {
                  iVar2 = process_0x20_byte_records(pvStack_10,uStack_14,_cfg_ac.auStack_ac);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  iVar2 = check_lens_update_status(pvStack_10,_cfg_ac.auStack_ac,param_2);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  iVar2 = allocate_and_link_event_node_105382e4((int)pvStack_10,uVar5,(int *)&_cfg_78.piStack_78,_cfg_ac.auStack_ac);
                  if (iVar2 != 0) {
                    return iVar2;
                  }
                  if (((param_2 & 0x200) != 0) &&
                     (iVar2 = init_param_struct_and_dispatch_1054019a((int)(pvStack_10),(void *)(_cfg_ac.auStack_ac)), iVar2 != 0)) {
                    decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                    return iVar2;
                  }
                }
                else {
                  iVar2 = FUN_10539f70((void *)(pvStack_10), (uint)(uStack_14), (uint *)(_cfg_ac.auStack_ac));
                  if (iVar2 == -0x11) {
                    iVar2 = check_lens_update_status(pvStack_10,_cfg_ac.auStack_ac,param_2);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    iVar2 = allocate_and_link_event_node_105382e4((int)pvStack_10,uVar5,(int *)&_cfg_78.piStack_78,_cfg_ac.auStack_ac);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    if (((param_2 & 0x200) != 0) &&
                       (iVar2 = init_param_struct_and_dispatch_1054019a((int)(pvStack_10),(void *)(_cfg_ac.auStack_ac)), iVar2 != 0)) {
                      decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                      return iVar2;
                    }
                  }
                  else {
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    _cfg_ac.uStack_8d = (uint8_t)in_stack_00000012;
                    _cfg_ac.iStack_9c = 0;
                    _cfg_ac.uStack_a0 = 0;
                    call_single_helper_1047f97e((uint32_t)(&_cfg_4c.auStack_44[0]));
                    _cfg_ac.uStack_96 = (ushort)(_cfg_4c.auStack_44[0] / 2) | (ushort)(_cfg_4c.auStack_44[1] << 5) |
                                (ushort)(_cfg_4c.auStack_44[2] << 0xb);
                    _cfg_ac.uStack_98 = (ushort)(((short)_cfg_4c.auStack_44[4] + 1) * 0x20 | (ushort)_cfg_4c.auStack_44[3] | ((short)_cfg_4c.auStack_44[5] + -0x50) * 0x200);
                    _cfg_ac.uStack_94 = _cfg_ac.uStack_98;
                    _cfg_ac.uStack_92 = _cfg_ac.uStack_96;
                    _cfg_ac.uStack_90 = _cfg_ac.uStack_98;
                    iVar2 = allocate_and_link_event_node_105382e4((int)pvStack_10,uVar5,(int *)&_cfg_78.piStack_78,_cfg_ac.auStack_ac);
                    if (iVar2 != 0) {
                      return iVar2;
                    }
                    *(uint32_t *)((int)pvStack_10 + 0x78) = 0;
                    iVar2 = process_buffered_data_block(pvStack_10,_cfg_ac.auStack_ac);
                    if (iVar2 != 0) {
                      decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                      return iVar2;
                    }
                  }
                }
                _cfg_78.uStack_70 = 1;
                _cfg_78.uStack_6c = _cfg_ac.uStack_98;
                _cfg_78.uStack_72 = (uint16_t)param_2;
                _cfg_78.uStack_6a = _cfg_ac.uStack_96;
                _cfg_78.iStack_68 = _cfg_ac.iStack_9c;
                _cfg_78.uStack_64 = _cfg_ac.uStack_a0;
                _cfg_78.auStack_60[0] = 0;
                _cfg_78.auStack_60[4] = 0;
                _cfg_4c.pvStack_4c = (void *)0x0;
                _cfg_4c.uStack_48 = 0;
                _cfg_78.uStack_74 = uVar5;
                if (_cfg_ac.iStack_9c != 0) {
                  if (param_2 == 0) {
                    iVar2 = FUN_1053d3a6((int)(pvStack_10), (int)(&_cfg_78.piStack_78));
                  }
                  else {
                    uVar3 = unsigned_divide(_cfg_ac.iStack_9c - 1,*(uint *)((int)pvStack_10 + 0x10));
                    iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)pvStack_10,_cfg_ac.uStack_a0,uVar3,&_cfg_78.auStack_60[0]);
                  }
                  if (iVar2 != 0) {
                    if (iVar2 == -0x1f5) {
                      iVar2 = -0x390;
                    }
                    release_heap_block_1047f9bc(_cfg_4c.pvStack_4c);
                    _cfg_4c.pvStack_4c = (void *)0x0;
                    try_primary_then_fallback_loader(pvStack_10);
                    decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                    return iVar2;
                  }
                  iVar2 = dispatch_lens_fw_update_step_1053d2bc((int)pvStack_10,_cfg_78.auStack_60[0],1,&uStack_c);
                  if (iVar2 != 0) {
                    release_heap_block_1047f9bc(_cfg_4c.pvStack_4c);
                    _cfg_4c.pvStack_4c = (void *)0x0;
                    try_primary_then_fallback_loader(pvStack_10);
                    decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                    return iVar2;
                  }
                  if (uStack_c <= *(uint *)((int)pvStack_10 + 0x50)) {
                    release_heap_block_1047f9bc(_cfg_4c.pvStack_4c);
                    _cfg_4c.pvStack_4c = (void *)0x0;
                    try_primary_then_fallback_loader(pvStack_10);
                    decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                    return -0x390;
                  }
                }
                if ((param_2 & 8) == 0) {
                  (*(int *)&_cfg_78.auStack_60[1]) = 0;
                  _cfg_78.auStack_60[2] = _cfg_ac.uStack_a0;
                }
                else {
                  (*(int *)&_cfg_78.auStack_60[1]) = _cfg_ac.iStack_9c;
                  _cfg_78.auStack_60[2] = _cfg_78.auStack_60[0];
                }
                _cfg_78.auStack_60[3] = 0;
                iVar4 = FUN_10538b86((int)(pvStack_10), (int *)(&_cfg_78.piStack_78), (uint *)(&iStack_1c));
                if (iVar4 == 0) {
                  if (((param_2 & 0x200) == 0) || (iVar4 = try_primary_then_fallback_loader(pvStack_10), iVar4 == 0)) {
                    iVar2 = iStack_1c;
                    if (iVar4 < 0) {
                      FUN_10538c98((uint32_t)(iStack_1c));
                      decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                      iVar2 = iVar4;
                    }
                  }
                  else {
                    FUN_10538c98((uint32_t)(iStack_1c));
                    decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
                    iVar2 = iVar4;
                  }
                }
                else {
                  release_heap_block_1047f9bc(_cfg_4c.pvStack_4c);
                  _cfg_4c.pvStack_4c = (void *)0x0;
                  try_primary_then_fallback_loader(pvStack_10);
                  decrement_lens_update_step(uVar5,_cfg_78.piStack_78);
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
