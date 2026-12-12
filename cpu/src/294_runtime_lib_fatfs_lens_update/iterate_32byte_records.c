/* @k10d iterate_32byte_records @ 0x10539a66
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Walks a buffer of 32-byte records, validating header bytes and dispatching each record
 *   to a helper.
 * summary:
 *   The function loops over a stream of 0x20-byte records pointed to by param_2. It checks
 *   the first byte for 0xe5 (skipping it) or 0x00 (returning an error), and inspects byte
 *   offset 0xb to determine the record type. Based on the type, it either increments
 *   counters, calls validate_block_sequence to process the record, or invokes a function at
 *   0x1053ab02 to transmit the record data. The function updates the offset and count
 *   fields in param_2 as it progresses through the buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x10539b9e) overlaps instruction at (ram,0x10539b9c)
    */

int iterate_32byte_records(uint32_t param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uintptr_t sp;
  int *piVar4;
  void *in_stack_00000010;
  uint32_t in_stack_00000014;
  /* stock frame offsets 0x2c8..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2c8[8];
    byte abStack_2c0[672];
    uint32_t auStack_20[4];
    byte* pbStack_10;
    uint uStack_c;
  } frame_;
  piVar4 = (int *)frame_.auStack_2c8;
  do {
    if (*(int *)(param_2 + 0x14) == 0) {
      if ((*(uint *)((int)in_stack_00000010 + 0x48) & 3) == 0) {
        return -999;
      }
      frame_.pbStack_10 = frame_.abStack_2c0;
      iVar2 = validate_and_dispatch_lens_write(in_stack_00000010,*(uint32_t *)(param_2 + 0x1c),&frame_.pbStack_10,&frame_.auStack_20[3])
      ;
      uVar1 = compute_modulo_10544c28(*(int *)(param_2 + 0x1c) - 1,frame_.auStack_20[3]);
    }
    else {
      uVar1 = *(uint *)(param_2 + 0x20);
      iVar2 = *(int *)(param_2 + 0x24);
      *piVar4 = (int)&frame_.auStack_20[3];
      piVar4[1] = param_2 + 0x20;
      iVar2 = write_block_with_offset_check(in_stack_00000010,uVar1,iVar2,(int *)&frame_.pbStack_10,(uint32_t *)*piVar4,
                           (uint *)piVar4[1]);
      while (frame_.auStack_20[3] < *(uint *)(param_2 + 0x24)) {
        *(uint *)(param_2 + 0x24) = *(uint *)(param_2 + 0x24) - frame_.auStack_20[3];
      }
      uVar1 = *(int *)(param_2 + 0x24) - 1;
    }
    if (iVar2 != 0) {
      return iVar2;
    }
    if (0x10000 < *(uint *)(param_2 + 0x1c)) {
      return -0x38f;
    }
    frame_.pbStack_10 = frame_.pbStack_10 + uVar1 * 0x20;
    uVar1 = frame_.auStack_20[3] - uVar1;
LAB_10539b4a:
    do {
      if (*frame_.pbStack_10 != 0xe5) {
        if (*frame_.pbStack_10 == 0) {
          return -2;
        }
        if (frame_.pbStack_10[0xb] == 0xf) {
          if ((*frame_.pbStack_10 & 0x40) == 0) {
            *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
            iVar2 = *(int *)(param_2 + 0x24) + 1;
            if (uVar1 < 2) {
              *(int *)(param_2 + 0x24) = iVar2;
              break;
            }
            *(int *)(param_2 + 0x24) = iVar2;
            uVar1 = uVar1 - 1;
            frame_.pbStack_10 = frame_.pbStack_10 + 0x20;
            goto LAB_10539b4a;
          }
          uVar3 = (*frame_.pbStack_10 & 0xffffffbf) + 1;
          if (0x15 < uVar3) {
            *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
            iVar2 = *(int *)(param_2 + 0x24) + 1;
            if (uVar1 < 2) {
              *(int *)(param_2 + 0x24) = iVar2;
              break;
            }
            *(int *)(param_2 + 0x24) = iVar2;
            uVar1 = uVar1 - 1;
            frame_.pbStack_10 = frame_.pbStack_10 + 0x20;
            goto LAB_10539b4a;
          }
          if (uVar1 < uVar3) {
            (*(int *)&frame_.auStack_20[0]) = *(int *)(param_2 + 0x20);
            frame_.auStack_20[1] = *(uint32_t *)(param_2 + 0x24);
            frame_.auStack_20[2] = uVar3;
            iVar2 = dispatch_param2_command((int)in_stack_00000010,(int *)&frame_.auStack_20[0],frame_.abStack_2c0);
            if (iVar2 != 0) {
              return iVar2;
            }
            iVar2 = validate_block_sequence(frame_.abStack_2c0,uVar3,&frame_.uStack_c);
            if (iVar2 != 0) {
              *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + frame_.uStack_c;
              *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + frame_.uStack_c;
              break;
            }
            FUN_1053ab02((int)(frame_.abStack_2c0), (int)(uVar3), (void *)(in_stack_00000014));
          }
          else {
            iVar2 = validate_block_sequence(frame_.pbStack_10,uVar3,&frame_.uStack_c);
            if (iVar2 != 0) {
              *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + frame_.uStack_c;
              *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + frame_.uStack_c;
              if (uVar1 <= frame_.uStack_c) break;
              uVar1 = uVar1 - frame_.uStack_c;
              frame_.pbStack_10 = frame_.pbStack_10 + frame_.uStack_c * 0x20;
              goto LAB_10539b4a;
            }
            FUN_1053ab02((int)(frame_.pbStack_10), (int)(uVar3), (void *)(in_stack_00000014));
          }
          *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + uVar3;
          *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + uVar3;
        }
        else {
          *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
          *(int *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + 1;
          if ((frame_.pbStack_10[0xb] & 8) != 0) {
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            frame_.pbStack_10 = frame_.pbStack_10 + 0x20;
            goto LAB_10539b4a;
          }
          FUN_1053ab02((int)(frame_.pbStack_10), (int)(1), (void *)(in_stack_00000014));
        }
        return 0;
      }
      *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
      *(int *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + 1;
      uVar1 = uVar1 - 1;
      frame_.pbStack_10 = frame_.pbStack_10 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}
