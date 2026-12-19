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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int run_seven_step_operation_sequence(char *param_1,uint param_2)

{
  void *pvVar1;
  int iVar2;
  uintptr_t sp;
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
