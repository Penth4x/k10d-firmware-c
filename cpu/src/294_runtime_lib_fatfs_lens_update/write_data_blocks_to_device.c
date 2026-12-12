/* @k10d write_data_blocks_to_device @ 0x10540342
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Writes data to a device in chunks, calculating offsets and updating progress counters
 *   in an output structure.
 * summary:
 *   The function validates input parameters and retrieves a device state pointer via a
 *   helper at 0x10538c70. It iterates through data blocks, calculating offsets using
 *   helpers at 0x10544c28 and 0x10544b44, and writes data using
 *   dispatch_lens_fw_update_step_1053d2bc and dispatch_lens_fw_update. It updates progress
 *   counters in the output structure and handles errors by returning negative codes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Removing unreachable block (ram,0x1054042a) */

int write_data_blocks_to_device(uint32_t param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uintptr_t sp;
  int in_stack_00000010;
  uint in_stack_00000014;
  int *in_stack_00000018;
  /* stock frame offsets 0x44..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_44[3];
    uint auStack_38[3];
    int auStack_2c[3];
    uint32_t uStack_20;
    uint uStack_1c;
    uint* puStack_18;
    uint32_t uStack_14;
    int iStack_10;
    int* piStack_c;
  } frame_;
  if ((in_stack_00000010 == 0) || (in_stack_00000018 == (int *)0x0)) {
    iVar1 = -0x16;
  }
  else {
    *in_stack_00000018 = 0;
    iVar1 = FUN_10538c70((uint32_t)(param_1), (int *)(&frame_.piStack_c));
    if (iVar1 == 0) {
      if (*(int *)(*frame_.piStack_c + 8) == 2) {
        if ((*(ushort *)((int)frame_.piStack_c + 6) & 1) == 0) {
          if (((uint)frame_.piStack_c[7] < (uint)frame_.piStack_c[4]) && (frame_.piStack_c[5] != 0)) {
            if (in_stack_00000014 == 0) {
              iVar1 = 0;
            }
            else if (frame_.piStack_c[8] == 0) {
              iVar1 = -999;
            }
            else {
              frame_.iStack_10 = *(int *)(*frame_.piStack_c + 0xc);
              if (*(short *)(*(int *)(frame_.iStack_10 + 100) + 0xe) == 0) {
                iVar1 = 0;
                (*(int *)&frame_.auStack_44[0]) = in_stack_00000010;
                frame_.auStack_2c[1] = 0;
                if (frame_.piStack_c[7] == 0) {
                  frame_.auStack_38[0] = frame_.piStack_c[5];
                  frame_.auStack_44[2] = 0;
                }
                else {
                  frame_.auStack_44[2] = compute_modulo_10544c28(frame_.piStack_c[7],*(uint *)(frame_.iStack_10 + 0x10));
                  if (frame_.auStack_44[2] == 0) {
                    iVar1 = dispatch_lens_fw_update_step_1053d2bc(frame_.iStack_10,frame_.piStack_c[8],1,&frame_.auStack_38[0]);
                    if (iVar1 != 0) {
LAB_10540650:
                      *in_stack_00000018 = (*(int *)&frame_.auStack_44[0]) - in_stack_00000010;
                      if ((*(int *)&frame_.auStack_44[0]) - in_stack_00000010 == 0) {
                        return iVar1;
                      }
                      frame_.piStack_c[8] = frame_.auStack_2c[0];
                      frame_.piStack_c[7] = frame_.piStack_c[7] + *in_stack_00000018;
                      return iVar1;
                    }
                  }
                  else {
                    frame_.auStack_38[0] = frame_.piStack_c[8];
                  }
                }
                iVar4 = frame_.iStack_10;
                if ((uint)(frame_.piStack_c[4] - frame_.piStack_c[7]) < in_stack_00000014) {
                  in_stack_00000014 = frame_.piStack_c[4] - frame_.piStack_c[7];
                }
                frame_.auStack_38[1] = 0;
                frame_.auStack_38[2] = 0;
                frame_.auStack_44[1] = in_stack_00000014;
                uVar2 = unsigned_divide(frame_.auStack_44[2] + in_stack_00000014,*(uint *)(frame_.iStack_10 + 0x10));
                uVar3 = compute_modulo_10544c28(frame_.auStack_44[2] + frame_.auStack_44[1],*(uint *)(iVar4 + 0x10));
                if (uVar3 != 0) {
                  uVar2 = uVar2 + 1;
                }
                if (frame_.piStack_c[0xb] != 0) {
                  iVar4 = frame_.piStack_c[0xb];
                  frame_.uStack_14 = 0;
                  iVar5 = 0;
                  frame_.uStack_20 = 1;
                  frame_.auStack_2c[2] = 8;
                  do {
                    if ((*(uint *)(iVar5 + iVar4) <= frame_.auStack_38[0]) &&
                       (frame_.auStack_38[0] < (uint)(*(int *)(iVar4 + iVar5 + 4) + *(int *)(iVar5 + iVar4))))
                    {
                      frame_.auStack_38[1] = *(int *)(iVar4 + iVar5 + 4) -
                                  (frame_.auStack_38[0] - *(int *)(iVar5 + iVar4));
                      if (uVar2 < frame_.auStack_38[1]) {
                        frame_.auStack_38[1] = uVar2;
                      }
                      iVar1 = FUN_105431d4((int)(frame_.iStack_10), (int *)(&frame_.auStack_38[0]), (uint32_t *)((int *)&frame_.auStack_44[0]), (int *)(&frame_.auStack_2c[0]));
                      frame_.auStack_44[2] = 0;
                      (*(int *)&frame_.auStack_44[0]) = (*(int *)&frame_.auStack_44[0]) + frame_.auStack_2c[1];
                      frame_.auStack_44[1] = frame_.auStack_44[1] - frame_.auStack_2c[1];
                      uVar2 = uVar2 - frame_.auStack_38[1];
                      if (iVar1 < 0) goto LAB_10540650;
                      if (frame_.auStack_44[1] == 0) break;
                      if (frame_.auStack_2c[2] == 0x40) {
                        frame_.auStack_38[0] = frame_.piStack_c[0xc];
                        frame_.auStack_38[1] = 0;
                        frame_.auStack_38[2] = 0;
                        break;
                      }
                      if (*(int *)(frame_.auStack_2c[2] + iVar4) == 0) {
                        iVar1 = -0x390;
                        goto LAB_10540650;
                      }
                      frame_.auStack_38[0] = *(uint *)(frame_.auStack_2c[2] + iVar4);
                    }
                    frame_.auStack_2c[2] = frame_.auStack_2c[2] + 8;
                    iVar5 = iVar5 + 8;
                  } while (frame_.auStack_2c[2] < 0x48);
                }
                do {
                  if (frame_.auStack_44[1] == 0) goto LAB_10540650;
                  frame_.uStack_1c = frame_.auStack_38[0];
                  if ((frame_.auStack_38[0] < 2) || (*(uint *)(frame_.iStack_10 + 0x4c) < frame_.auStack_38[0])) {
                    iVar1 = -0x390;
                    goto LAB_10540650;
                  }
                  iVar1 = dispatch_lens_fw_update(frame_.iStack_10,uVar2,&frame_.auStack_38[0]);
                  if (iVar1 < 0) goto LAB_10540650;
                  if (uVar2 < frame_.auStack_38[1]) {
                    frame_.auStack_38[1] = uVar2;
                  }
                  frame_.puStack_18 = &frame_.auStack_38[0];
                  iVar1 = FUN_105431d4((int)(frame_.iStack_10), (int *)(&frame_.auStack_38[0]), (uint32_t *)((int *)&frame_.auStack_44[0]), (int *)(&frame_.auStack_2c[0]));
                  frame_.auStack_44[2] = 0;
                  (*(int *)&frame_.auStack_44[0]) = (*(int *)&frame_.auStack_44[0]) + frame_.auStack_2c[1];
                  frame_.auStack_44[1] = frame_.auStack_44[1] - frame_.auStack_2c[1];
                  uVar2 = uVar2 - frame_.auStack_38[1];
                  if (iVar1 < 0) goto LAB_10540650;
                  frame_.auStack_38[0] = frame_.auStack_38[2];
                } while( true );
              }
              iVar1 = -6;
            }
          }
          else {
            iVar1 = -0x1f5;
          }
        }
        else {
          iVar1 = -0x1ff;
        }
      }
      else {
        iVar1 = -9;
      }
    }
  }
  return iVar1;
}
