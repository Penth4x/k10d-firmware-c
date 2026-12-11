/* @k10d run_seven_step_state_sequence_10540d3e @ 0x10540d3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Validates a context object and executes a gated sequence of seven helper calls with
 *   cleanup on failure.
 * summary:
 *   The function calls dispatch_parsed_string_result to initialize a context pointer and
 *   checks specific fields at offsets 0x64 and 0x7c. If valid, it proceeds through a chain
 *   of calls (resolve_file_path_and_read, process_0x20_byte_records,
 *   allocate_and_link_event_node_105382e4, etc.) gated by bit flags in a local byte.
 *   Cleanup functions decrement_lens_update_step and try_primary_then_fallback_loader are
 *   invoked on various failure paths. The specific subsystem is not determinable from the
 *   pseudocode alone, despite the module name.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int run_seven_step_state_sequence_10540d3e(char *param_1)

{
  void *pvVar1;
  int iVar2;
  uintptr_t sp;
  uint32_t *puVar3;
  /* stock frame offsets 0x50..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_50[4];
    uint8_t pad_0_[52];
    char* pcStack_18;
    int* piStack_14;
    uint uStack_10;
    void* pvStack_c;
  } frame_;
  struct {   /* stock frame layout: SP-0x4c .. SP-0x2c (0x20 bytes) */
    uint auStack_4c[3];  /* +0x00 */
    int iStack_40;  /* +0x0c */
    uint8_t _pad_10[15];  /* +0x10 */
    byte bStack_2d;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_4c;
  puVar3 = (uint32_t *)frame_.auStack_50;
  iVar2 = dispatch_parsed_string_result(param_1,&frame_.pvStack_c,&frame_.pcStack_18);
  pvVar1 = frame_.pvStack_c;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_c + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_c + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_c + 0x78) = 0;
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_18,(int *)&frame_.uStack_10,(int *)_cfg_4c.auStack_4c,
                             (int *)*puVar3);
        if (iVar2 == 0) {
          iVar2 = process_0x20_byte_records(frame_.pvStack_c,frame_.uStack_10,_cfg_4c.auStack_4c);
        }
        else if (iVar2 == -0x191) {
          iVar2 = -0x1f6;
        }
        if (iVar2 == 0) {
          if ((_cfg_4c.bStack_2d & 0x10) == 0) {
            iVar2 = -0x14;
          }
          else if ((_cfg_4c.bStack_2d & 1) == 0) {
            iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_c,0xf,(int *)&frame_.piStack_14,_cfg_4c.auStack_4c);
            if (iVar2 == 0) {
              iVar2 = FUN_1053a314((void *)(frame_.pvStack_c), (uint)(_cfg_4c.iStack_40));
              if (iVar2 == 0) {
                iVar2 = init_buffer_with_0xe5_padding(frame_.pvStack_c,_cfg_4c.auStack_4c);
                if (iVar2 == 0) {
                  if ((_cfg_4c.iStack_40 == 0) || (iVar2 = FUN_1053d1a4((void *)(frame_.pvStack_c), (uint)(__frv_reg_unset(5))), iVar2 == 0)) {
                    iVar2 = decrement_lens_update_step(0xf,frame_.piStack_14);
                    if (iVar2 == 0) {
                      iVar2 = try_primary_then_fallback_loader(frame_.pvStack_c);
                    }
                    else {
                      try_primary_then_fallback_loader(frame_.pvStack_c);
                    }
                  }
                  else {
                    decrement_lens_update_step(0xf,frame_.piStack_14);
                    try_primary_then_fallback_loader(frame_.pvStack_c);
                  }
                }
                else {
                  decrement_lens_update_step(0xf,frame_.piStack_14);
                  try_primary_then_fallback_loader(frame_.pvStack_c);
                }
              }
              else {
                decrement_lens_update_step(0xf,frame_.piStack_14);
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
