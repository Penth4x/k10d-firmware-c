/* @k10d process_sensor_readout_request_104e6a1e @ 0x104e6a1e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Validates and executes a sensor readout or data transfer operation with error handling
 *   and resource cleanup.
 * summary:
 *   The function validates input flags and object state before initiating a multi-step data
 *   operation. It calls helper functions to prepare buffers, transfer data, and finalize
 *   the process, returning specific error codes for various failure conditions. On error,
 *   it cleans up allocated resources and releases locks.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x104e6b80) overlaps instruction at (ram,0x104e6b7e)
    */

int process_sensor_readout_request_104e6a1e(uint32_t param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  void *pvVar4;
  ushort uVar5;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x2bc .. SP-0x80 (filled by swap_lens_info_fields) */
    int auStack_2bc[2];        /* +0x00 .. +0x07 */
    uint32_t _pad_2b4;         /* +0x08 .. +0x0b */
    uint uStack_2b0;           /* +0x0c .. +0x0f */
    int iStack_2ac;            /* +0x10 .. +0x13 */
    uint16_t uStack_2a8;       /* +0x14 .. +0x15 */
    uint16_t uStack_2a6;       /* +0x16 .. +0x17 */
    uint8_t _tail_2a4[0x224];  /* +0x18 .. +0x23b */
  } _cfg_2bc;
  struct {   /* stock frame layout: the callee reads past piStack_80 */
    int * piStack_80;
    ushort uStack_7c;
    uint16_t uStack_7a;
    uint32_t uStack_78;
    uint16_t uStack_74;
    uint16_t uStack_72;
    int iStack_70;
    uint uStack_6c;
    uint32_t auStack_68[5];
  } _cfg_80;
  struct {   /* stock frame layout: the callee reads past pvStack_54 */
    void * pvStack_54;
    uint32_t uStack_50;
    int auStack_4c[2];
    uint32_t uStack_44;
  } _cfg_54;
  uint8_t auStack_40 [32];
  uint8_t *puStack_20;
  int *piStack_1c;
  uint uStack_18;
  int iStack_14;
  int *piStack_10;
  uint uStack_c;
  
  if ((param_2 & 0xfffffcf4) == 0) {
    if ((((param_2 & 1) == 0) && ((param_2 & 2) == 0)) && (param_2 != 0)) {
      iVar1 = -0x16;
    }
    else if ((param_2 & 0x100) == 0) {
      iVar1 = FUN_10538c70((uint32_t)(param_1), (int *)(&piStack_10));
      if (iVar1 == 0) {
        if (*(int *)(*piStack_10 + 8) == 1) {
          pvVar4 = *(void **)(*piStack_10 + 0xc);
          if (*(short *)(*(int *)((int)pvVar4 + 100) + 0xe) == 0) {
            if ((param_2 == 0) || (*(int *)((int)pvVar4 + 0x7c) != 1)) {
              uVar5 = 6;
              if (param_2 != 0) {
                uVar5 = 7;
              }
              if ((uint)piStack_10[9] < 2) {
                iVar1 = -0x334;
              }
              else {
                _cfg_54.auStack_4c[0] = piStack_10[8];
                _cfg_54.auStack_4c[1] = piStack_10[9] + -1;
                _cfg_54.uStack_44 = 1;
                puStack_20 = auStack_40;
                iVar1 = dispatch_param2_command((int)pvVar4,&_cfg_54.auStack_4c[0],puStack_20);
                if (iVar1 == 0) {
                  piStack_1c = &_cfg_2bc.auStack_2bc[0];
                  swap_lens_info_fields(puStack_20,1,piStack_1c);
                  _cfg_2bc.auStack_2bc[0] = piStack_10[5];
                  _cfg_2bc.auStack_2bc[1] = piStack_10[7] + -1;
                  iVar1 = check_flag_and_dispatch_104e6dd0(pvVar4,piStack_1c,param_2);
                  if ((iVar1 == 0) &&
                     (iVar1 = allocate_and_link_event_node_105382e4((int)pvVar4,uVar5,(int *)&_cfg_80.piStack_80,piStack_1c),
                     iVar1 == 0)) {
                    uStack_18 = param_2 & 0x200;
                    if ((uStack_18 == 0) || (iVar1 = init_struct_and_dispatch((int)(pvVar4),(void *)(piStack_1c)), iVar1 == 0)
                       ) {
                      _cfg_80.uStack_78 = 1;
                      _cfg_80.uStack_7a = (uint16_t)param_2;
                      _cfg_80.uStack_74 = _cfg_2bc.uStack_2a8;
                      _cfg_80.uStack_72 = _cfg_2bc.uStack_2a6;
                      _cfg_80.iStack_70 = _cfg_2bc.iStack_2ac;
                      _cfg_80.uStack_6c = _cfg_2bc.uStack_2b0;
                      _cfg_80.auStack_68[0] = 0;
                      _cfg_80.auStack_68[4] = 0;
                      _cfg_54.pvStack_54 = (void *)0x0;
                      _cfg_54.uStack_50 = 0;
                      _cfg_80.uStack_7c = uVar5;
                      if (_cfg_2bc.iStack_2ac != 0) {
                        if (param_2 == 0) {
                          iVar1 = FUN_1053d3a6((int)(pvVar4), (int)(&_cfg_80.piStack_80));
                        }
                        else {
                          uVar2 = unsigned_divide(_cfg_2bc.iStack_2ac - 1,*(uint *)((int)pvVar4 + 0x10));
                          iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar4,_cfg_2bc.uStack_2b0,uVar2,&_cfg_80.auStack_68[0]);
                        }
                        if (iVar1 != 0) {
                          if (iVar1 == -0x1f5) {
                            iVar1 = -0x390;
                          }
                          release_heap_block_1047f9bc(_cfg_54.pvStack_54);
                          _cfg_54.pvStack_54 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
                          return iVar1;
                        }
                        iVar1 = dispatch_lens_fw_update_step_1053d2bc((int)pvVar4,_cfg_80.auStack_68[0],1,&uStack_c);
                        if (iVar1 != 0) {
                          release_heap_block_1047f9bc(_cfg_54.pvStack_54);
                          _cfg_54.pvStack_54 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
                          return iVar1;
                        }
                        if (uStack_c <= *(uint *)((int)pvVar4 + 0x50)) {
                          release_heap_block_1047f9bc(_cfg_54.pvStack_54);
                          _cfg_54.pvStack_54 = (void *)0x0;
                          try_primary_then_fallback_loader(pvVar4);
                          decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
                          return -0x390;
                        }
                      }
                      if ((param_2 & 8) == 0) {
                        (*(int *)&_cfg_80.auStack_68[1]) = 0;
                        _cfg_80.auStack_68[2] = _cfg_2bc.uStack_2b0;
                      }
                      else {
                        (*(int *)&_cfg_80.auStack_68[1]) = _cfg_2bc.iStack_2ac;
                        _cfg_80.auStack_68[2] = _cfg_80.auStack_68[0];
                      }
                      _cfg_80.auStack_68[3] = 0;
                      iVar3 = FUN_10538b86((int)(pvVar4), (int *)(&_cfg_80.piStack_80), (uint *)(&iStack_14));
                      if (iVar3 == 0) {
                        if ((uStack_18 == 0) || (iVar3 = try_primary_then_fallback_loader(pvVar4), iVar3 == 0)) {
                          iVar1 = iStack_14;
                          if (iVar3 < 0) {
                            FUN_10538c98((uint32_t)(iStack_14));
                            decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
                            iVar1 = iVar3;
                          }
                        }
                        else {
                          FUN_10538c98((uint32_t)(iStack_14));
                          decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
                          iVar1 = iVar3;
                        }
                      }
                      else {
                        release_heap_block_1047f9bc(_cfg_54.pvStack_54);
                        _cfg_54.pvStack_54 = (void *)0x0;
                        try_primary_then_fallback_loader(pvVar4);
                        decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
                        iVar1 = iVar3;
                      }
                    }
                    else {
                      decrement_lens_update_step(uVar5,_cfg_80.piStack_80);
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
