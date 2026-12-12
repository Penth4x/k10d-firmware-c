/* @k10d run_lens_update_sequence_1053f8e0 @ 0x1053f8e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Orchestrates a multi-step lens update sequence with state validation and error cleanup.
 * summary:
 *   The function validates the input object's state (checking fields at offsets 0x64 and
 *   0x7c) and proceeds through a series of helper calls: resolve_file_path_and_read, a
 *   direct call at 0x10539f70, allocate_and_link_event_node_105382e4,
 *   send_lens_command_block, and process_buffered_data_block. It constructs a parameter
 *   block on the stack (uStack_52..auStack_64[0]) from values returned by
 *   call_single_helper_1047f97e. On success, it calls decrement_lens_update_step and
 *   try_primary_then_fallback_loader; on failure, it invokes cleanup routines like
 *   dispatch_lens_fw_update_step_1053d138. The module context suggests lens firmware
 *   update, but the specific 'firmware' nature is not explicitly verified in the code
 *   itself.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int run_lens_update_sequence_1053f8e0(char *param_1)

{
  void *pvVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uintptr_t sp;
  int *piVar5;
  /* stock frame offsets 0x74..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_74[4];
    uint8_t pad_0_[52];
    int auStack_3c[3];
    uint8_t pad_1_[2];
    ushort uStack_2e;
    uint8_t pad_2_[2];
    short sStack_2a;
    uint8_t pad_3_[2];
    short sStack_26;
    uint8_t pad_4_[12];
    char* pcStack_18;
    int* piStack_14;
    int iStack_10;
    void* pvStack_c;
  } frame_;
  struct {   /* stock frame layout: SP-0x70 .. SP-0x50 (0x20 bytes) */
    uint auStack_70[3];  /* +0x00 */
    uint32_t auStack_64[2];  /* +0x0c */
    ushort uStack_5c;  /* +0x14 */
    ushort uStack_5a;  /* +0x16 */
    ushort uStack_58;  /* +0x18 */
    ushort uStack_56;  /* +0x1a */
    ushort uStack_54;  /* +0x1c */
    uint8_t uStack_52;  /* +0x1e */
    byte bStack_51;  /* +0x1f */
    uint8_t _entry_tail_20[0x14];  /* +0x20: the rest of the 0x34-byte directory entry the path lookup fills */
  } _cfg_70;
  piVar5 = (int *)frame_.auStack_74;
  iVar2 = dispatch_parsed_string_result(param_1,&frame_.pvStack_c,&frame_.pcStack_18);
  pvVar1 = frame_.pvStack_c;
  if (iVar2 == 0) {
    if (*(short *)(*(int *)((int)frame_.pvStack_c + 100) + 0xe) == 0) {
      if (*(int *)((int)frame_.pvStack_c + 0x7c) == 1) {
        iVar2 = -0x1e;
      }
      else {
        *(uint32_t *)((int)frame_.pvStack_c + 0x78) = 0;
        *piVar5 = 0;
        iVar2 = resolve_file_path_and_read((int)pvVar1,frame_.pcStack_18,&frame_.iStack_10,(int *)_cfg_70.auStack_70,(int *)*piVar5);
        if (iVar2 == 0) {
          iVar2 = FUN_10539f70((void *)(frame_.pvStack_c), (uint)(frame_.iStack_10), (uint *)(_cfg_70.auStack_70));
          if ((iVar2 == 0) &&
             (iVar2 = allocate_and_link_event_node_105382e4((int)frame_.pvStack_c,0x13,(int *)&frame_.piStack_14,_cfg_70.auStack_70), iVar2 == 0))
          {
            _cfg_70.bStack_51 = _cfg_70.bStack_51 | 0x10;
            call_single_helper_1047f97e((uint32_t)(&frame_.auStack_3c[0]));
            pvVar1 = frame_.pvStack_c;
            _cfg_70.uStack_5a = (ushort)(frame_.auStack_3c[0] / 2) | (ushort)(frame_.auStack_3c[1] << 5) |
                        (ushort)(frame_.auStack_3c[2] << 0xb);
            uVar4 = (uint)_cfg_70.uStack_5a;
            _cfg_70.uStack_5c = (frame_.sStack_2a + 1) * 0x20 | frame_.uStack_2e | (frame_.sStack_26 + -0x50) * 0x200;
            _cfg_70.uStack_52 = 0;
            uVar3 = (uint)_cfg_70.uStack_5c;
            _cfg_70.auStack_64[1] = 0;
            _cfg_70.uStack_58 = _cfg_70.uStack_5c;
            _cfg_70.uStack_56 = _cfg_70.uStack_5a;
            _cfg_70.uStack_54 = _cfg_70.uStack_5c;
            *piVar5 = (int)&_cfg_70.auStack_64[0];
            iVar2 = send_lens_command_block(pvVar1,uVar3,uVar4,_cfg_70.auStack_70[0],(uint *)*piVar5);
            if (iVar2 == 0) {
              iVar2 = process_buffered_data_block(frame_.pvStack_c,_cfg_70.auStack_70);
              if (iVar2 == 0) {
                iVar2 = decrement_lens_update_step(0x13,frame_.piStack_14);
                if (iVar2 == 0) {
                  iVar2 = try_primary_then_fallback_loader(frame_.pvStack_c);
                }
                else {
                  try_primary_then_fallback_loader(frame_.pvStack_c);
                }
              }
              else {
                dispatch_lens_fw_update_step_1053d138(frame_.pvStack_c,_cfg_70.auStack_64[0],*(uint32_t *)((int)frame_.pvStack_c + 0x54),0);
                decrement_lens_update_step(0x13,frame_.piStack_14);
                try_primary_then_fallback_loader(frame_.pvStack_c);
              }
            }
            else {
              decrement_lens_update_step(0x13,frame_.piStack_14);
              try_primary_then_fallback_loader(frame_.pvStack_c);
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
