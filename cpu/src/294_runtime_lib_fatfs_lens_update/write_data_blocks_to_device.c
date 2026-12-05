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
  uint32_t auStack_44[3];
  uint auStack_38[3];
  int auStack_2c[3];
  uint32_t uStack_20;
  uint uStack_1c;
  uint *puStack_18;
  uint32_t uStack_14;
  int iStack_10;
  int *piStack_c;
  
  if ((in_stack_00000010 == 0) || (in_stack_00000018 == (int *)0x0)) {
    iVar1 = -0x16;
  }
  else {
    *in_stack_00000018 = 0;
    iVar1 = (*(code *)0x10538c70/*ROM*/)(param_1,&piStack_c);
    if (iVar1 == 0) {
      if (*(int *)(*piStack_c + 8) == 2) {
        if ((*(ushort *)((int)piStack_c + 6) & 1) == 0) {
          if (((uint)piStack_c[7] < (uint)piStack_c[4]) && (piStack_c[5] != 0)) {
            if (in_stack_00000014 == 0) {
              iVar1 = 0;
            }
            else if (piStack_c[8] == 0) {
              iVar1 = -999;
            }
            else {
              iStack_10 = *(int *)(*piStack_c + 0xc);
              if (*(short *)(*(int *)(iStack_10 + 100) + 0xe) == 0) {
                iVar1 = 0;
                (*(int *)&auStack_44[0]) = in_stack_00000010;
                auStack_2c[1] = 0;
                if (piStack_c[7] == 0) {
                  auStack_38[0] = piStack_c[5];
                  auStack_44[2] = 0;
                }
                else {
                  auStack_44[2] = compute_modulo_10544c28(piStack_c[7],*(uint *)(iStack_10 + 0x10));
                  if (auStack_44[2] == 0) {
                    iVar1 = dispatch_lens_fw_update_step_1053d2bc(iStack_10,piStack_c[8],1,&auStack_38[0]);
                    if (iVar1 != 0) {
LAB_10540650:
                      *in_stack_00000018 = (*(int *)&auStack_44[0]) - in_stack_00000010;
                      if ((*(int *)&auStack_44[0]) - in_stack_00000010 == 0) {
                        return iVar1;
                      }
                      piStack_c[8] = auStack_2c[0];
                      piStack_c[7] = piStack_c[7] + *in_stack_00000018;
                      return iVar1;
                    }
                  }
                  else {
                    auStack_38[0] = piStack_c[8];
                  }
                }
                iVar4 = iStack_10;
                if ((uint)(piStack_c[4] - piStack_c[7]) < in_stack_00000014) {
                  in_stack_00000014 = piStack_c[4] - piStack_c[7];
                }
                auStack_38[1] = 0;
                auStack_38[2] = 0;
                auStack_44[1] = in_stack_00000014;
                uVar2 = unsigned_divide(auStack_44[2] + in_stack_00000014,*(uint *)(iStack_10 + 0x10));
                uVar3 = compute_modulo_10544c28(auStack_44[2] + auStack_44[1],*(uint *)(iVar4 + 0x10));
                if (uVar3 != 0) {
                  uVar2 = uVar2 + 1;
                }
                if (piStack_c[0xb] != 0) {
                  iVar4 = piStack_c[0xb];
                  uStack_14 = 0;
                  iVar5 = 0;
                  uStack_20 = 1;
                  auStack_2c[2] = 8;
                  do {
                    if ((*(uint *)(iVar5 + iVar4) <= auStack_38[0]) &&
                       (auStack_38[0] < (uint)(*(int *)(iVar4 + iVar5 + 4) + *(int *)(iVar5 + iVar4))))
                    {
                      auStack_38[1] = *(int *)(iVar4 + iVar5 + 4) -
                                  (auStack_38[0] - *(int *)(iVar5 + iVar4));
                      if (uVar2 < auStack_38[1]) {
                        auStack_38[1] = uVar2;
                      }
                      iVar1 = (*(code *)0x105431d4/*ROM*/)(iStack_10,&auStack_38[0],(int *)&auStack_44[0],&auStack_2c[0]);
                      auStack_44[2] = 0;
                      (*(int *)&auStack_44[0]) = (*(int *)&auStack_44[0]) + auStack_2c[1];
                      auStack_44[1] = auStack_44[1] - auStack_2c[1];
                      uVar2 = uVar2 - auStack_38[1];
                      if (iVar1 < 0) goto LAB_10540650;
                      if (auStack_44[1] == 0) break;
                      if (auStack_2c[2] == 0x40) {
                        auStack_38[0] = piStack_c[0xc];
                        auStack_38[1] = 0;
                        auStack_38[2] = 0;
                        break;
                      }
                      if (*(int *)(auStack_2c[2] + iVar4) == 0) {
                        iVar1 = -0x390;
                        goto LAB_10540650;
                      }
                      auStack_38[0] = *(uint *)(auStack_2c[2] + iVar4);
                    }
                    auStack_2c[2] = auStack_2c[2] + 8;
                    iVar5 = iVar5 + 8;
                  } while (auStack_2c[2] < 0x48);
                }
                do {
                  if (auStack_44[1] == 0) goto LAB_10540650;
                  uStack_1c = auStack_38[0];
                  if ((auStack_38[0] < 2) || (*(uint *)(iStack_10 + 0x4c) < auStack_38[0])) {
                    iVar1 = -0x390;
                    goto LAB_10540650;
                  }
                  iVar1 = dispatch_lens_fw_update(iStack_10,uVar2,&auStack_38[0]);
                  if (iVar1 < 0) goto LAB_10540650;
                  if (uVar2 < auStack_38[1]) {
                    auStack_38[1] = uVar2;
                  }
                  puStack_18 = &auStack_38[0];
                  iVar1 = (*(code *)0x105431d4/*ROM*/)(iStack_10,&auStack_38[0],(int *)&auStack_44[0],&auStack_2c[0]);
                  auStack_44[2] = 0;
                  (*(int *)&auStack_44[0]) = (*(int *)&auStack_44[0]) + auStack_2c[1];
                  auStack_44[1] = auStack_44[1] - auStack_2c[1];
                  uVar2 = uVar2 - auStack_38[1];
                  if (iVar1 < 0) goto LAB_10540650;
                  auStack_38[0] = auStack_38[2];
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
