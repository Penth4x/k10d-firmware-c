/* @k10d run_seven_step_state_sequence_10540d3c @ 0x10540d3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 402 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_two_buffer_transfer 0x10540886)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int run_seven_step_state_sequence_10540d3c(uint32_t param_1)

{
  void *pvVar1;
  int iVar2;
  uintptr_t sp;
  uint32_t *puVar3;
  /* stock frame offsets 0x58..0x10: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_58[1];
    uint auStack_54[3];
    int iStack_48;
    uint8_t pad_0_[15];
    byte bStack_35;
    uint8_t pad_1_[20];
    char* pcStack_20;
    int* piStack_1c;
    uint uStack_18;
    void* pvStack_14;
  } frame_;
  puVar3 = (uint32_t *)frame_.auStack_58;
  iVar2 = dispatch_parsed_string_result((char *)param_1, &frame_.pvStack_14, (int *)&frame_.pcStack_20);
  pvVar1 = frame_.pvStack_14;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_14 + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_14 + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_14 + 0x78) = 0;
        *puVar3 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_20,(int *)&frame_.uStack_18,(int *)frame_.auStack_54,
                             (int *)*puVar3);
        if (iVar2 == 0) {
          iVar2 = process_0x20_byte_records(frame_.pvStack_14,frame_.uStack_18,frame_.auStack_54);
        }
        else if (iVar2 == -0x191) {
          iVar2 = -0x1f6;
        }
        if (iVar2 == 0) {
          if ((frame_.bStack_35 & 0x10) == 0) {
            iVar2 = -0x14;
          }
          else if ((frame_.bStack_35 & 1) == 0) {
            iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_14,0xf,(int *)&frame_.piStack_1c,frame_.auStack_54);
            if (iVar2 == 0) {
              iVar2 = iterate_0x20_byte_records((void *)(frame_.pvStack_14), (uint)(frame_.iStack_48));
              if (iVar2 == 0) {
                iVar2 = init_buffer_with_0xe5_padding(frame_.pvStack_14,frame_.auStack_54);
                if (iVar2 == 0) {
                  if ((frame_.iStack_48 == 0) || (iVar2 = loop_process_param_blocks((void *)(frame_.pvStack_14), frame_.iStack_48), iVar2 == 0)) {
                    iVar2 = decrement_lens_update_step(0xf,frame_.piStack_1c);
                    if (iVar2 == 0) {
                      iVar2 = try_primary_then_fallback_loader(frame_.pvStack_14);
                    }
                    else {
                      try_primary_then_fallback_loader(frame_.pvStack_14);
                    }
                  }
                  else {
                    decrement_lens_update_step(0xf,frame_.piStack_1c);
                    try_primary_then_fallback_loader(frame_.pvStack_14);
                  }
                }
                else {
                  decrement_lens_update_step(0xf,frame_.piStack_1c);
                  try_primary_then_fallback_loader(frame_.pvStack_14);
                }
              }
              else {
                decrement_lens_update_step(0xf,frame_.piStack_1c);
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
