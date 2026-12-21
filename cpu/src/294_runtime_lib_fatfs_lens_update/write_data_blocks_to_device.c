/* @k10d write_data_blocks_to_device @ 0x1054033e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 834 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after execute_lens_operation 0x10540238)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_node_pool.h"
/* WARNING: Removing unreachable block (ram,0x1054042a) */

int write_data_blocks_to_device(uint32_t param_1,int param_2,uint param_3,int *param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  /* stock frame offsets 0x60..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_60;
    uint uStack_5c;
    uint uStack_58;
    uint uStack_54;
    uint uStack_50;
    uint uStack_4c;
    int iStack_48;
    int iStack_44;
    int iStack_40;
    uint32_t uStack_3c;
    uint uStack_38;
    uint* puStack_34;
    uint32_t uStack_30;
    int iStack_2c;
    int* piStack_28;
  } frame_;
  if ((param_2 == 0) || (param_4 == (int *)0x0)) {
    iVar1 = -0x16;
  }
  else {
    *param_4 = 0;
    iVar1 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&frame_.piStack_28));
    if (iVar1 == 0) {
      if (*(int *)(*frame_.piStack_28 + 8) == 2) {
        if ((*(ushort *)((int)frame_.piStack_28 + 6) & 1) == 0) {
          if (((uint)frame_.piStack_28[7] < (uint)frame_.piStack_28[4]) && (frame_.piStack_28[5] != 0)) {
            if (param_3 == 0) {
              iVar1 = 0;
            }
            else if (frame_.piStack_28[8] == 0) {
              iVar1 = -999;
            }
            else {
              frame_.iStack_2c = *(int *)(*frame_.piStack_28 + 0xc);
              if (*(short *)(*(int *)(frame_.iStack_2c + 100) + 0xe) == 0) {
                iVar1 = 0;
                frame_.iStack_44 = 0;
                frame_.iStack_60 = param_2;
                if (frame_.piStack_28[7] == 0) {
                  frame_.uStack_54 = frame_.piStack_28[5];
                  frame_.uStack_58 = 0;
                }
                else {
                  frame_.uStack_58 = compute_modulo_10544c28(frame_.piStack_28[7],*(uint *)(frame_.iStack_2c + 0x10));
                  if (frame_.uStack_58 == 0) {
                    iVar1 = dispatch_lens_fw_update_step_1053d2bc(frame_.iStack_2c,frame_.piStack_28[8],1,&frame_.uStack_54);
                    if (iVar1 != 0) {
LAB_10540650:
                      *param_4 = frame_.iStack_60 - param_2;
                      if (frame_.iStack_60 - param_2 == 0) {
                        return iVar1;
                      }
                      frame_.piStack_28[8] = frame_.iStack_48;
                      frame_.piStack_28[7] = frame_.piStack_28[7] + *param_4;
                      return iVar1;
                    }
                  }
                  else {
                    frame_.uStack_54 = frame_.piStack_28[8];
                  }
                }
                iVar4 = frame_.iStack_2c;
                if ((uint)(frame_.piStack_28[4] - frame_.piStack_28[7]) < param_3) {
                  param_3 = frame_.piStack_28[4] - frame_.piStack_28[7];
                }
                frame_.uStack_50 = 0;
                frame_.uStack_4c = 0;
                frame_.uStack_5c = param_3;
                uVar2 = unsigned_divide(frame_.uStack_58 + param_3,*(uint *)(frame_.iStack_2c + 0x10));
                uVar3 = compute_modulo_10544c28(frame_.uStack_58 + frame_.uStack_5c,*(uint *)(iVar4 + 0x10));
                if (uVar3 != 0) {
                  uVar2 = uVar2 + 1;
                }
                if (frame_.piStack_28[0xb] != 0) {
                  iVar4 = frame_.piStack_28[0xb];
                  frame_.uStack_30 = 0;
                  iVar5 = 0;
                  frame_.uStack_3c = 1;
                  frame_.iStack_40 = 8;
                  do {
                    if ((*(uint *)(iVar5 + iVar4) <= frame_.uStack_54) &&
                       (frame_.uStack_54 < (uint)(*(int *)(iVar4 + iVar5 + 4) + *(int *)(iVar5 + iVar4))))
                    {
                      frame_.uStack_50 = *(int *)(iVar4 + iVar5 + 4) -
                                  (frame_.uStack_54 - *(int *)(iVar5 + iVar4));
                      if (uVar2 < frame_.uStack_50) {
                        frame_.uStack_50 = uVar2;
                      }
                      iVar1 = calculate_lens_fw_transfer_bounds((int)(frame_.iStack_2c), (int *)(&frame_.uStack_54), (uint32_t *)(&frame_.iStack_60), (int *)(&frame_.iStack_48));
                      frame_.uStack_58 = 0;
                      frame_.iStack_60 = frame_.iStack_60 + frame_.iStack_44;
                      frame_.uStack_5c = frame_.uStack_5c - frame_.iStack_44;
                      uVar2 = uVar2 - frame_.uStack_50;
                      if (iVar1 < 0) goto LAB_10540650;
                      if (frame_.uStack_5c == 0) break;
                      if (frame_.iStack_40 == 0x40) {
                        frame_.uStack_54 = frame_.piStack_28[0xc];
                        frame_.uStack_50 = 0;
                        frame_.uStack_4c = 0;
                        break;
                      }
                      if (*(int *)(frame_.iStack_40 + iVar4) == 0) {
                        iVar1 = -0x390;
                        goto LAB_10540650;
                      }
                      frame_.uStack_54 = *(uint *)(frame_.iStack_40 + iVar4);
                    }
                    frame_.iStack_40 = frame_.iStack_40 + 8;
                    iVar5 = iVar5 + 8;
                  } while (frame_.iStack_40 < 0x48);
                }
                do {
                  if (frame_.uStack_5c == 0) goto LAB_10540650;
                  frame_.uStack_38 = frame_.uStack_54;
                  if ((frame_.uStack_54 < 2) || (*(uint *)(frame_.iStack_2c + 0x4c) < frame_.uStack_54)) {
                    iVar1 = -0x390;
                    goto LAB_10540650;
                  }
                  iVar1 = dispatch_lens_fw_update(frame_.iStack_2c,uVar2,&frame_.uStack_54);
                  if (iVar1 < 0) goto LAB_10540650;
                  if (uVar2 < frame_.uStack_50) {
                    frame_.uStack_50 = uVar2;
                  }
                  frame_.puStack_34 = &frame_.uStack_54;
                  iVar1 = calculate_lens_fw_transfer_bounds((int)(frame_.iStack_2c), (int *)(&frame_.uStack_54), (uint32_t *)(&frame_.iStack_60), (int *)(&frame_.iStack_48));
                  frame_.uStack_58 = 0;
                  frame_.iStack_60 = frame_.iStack_60 + frame_.iStack_44;
                  frame_.uStack_5c = frame_.uStack_5c - frame_.iStack_44;
                  uVar2 = uVar2 - frame_.uStack_50;
                  if (iVar1 < 0) goto LAB_10540650;
                  frame_.uStack_54 = frame_.uStack_4c;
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
