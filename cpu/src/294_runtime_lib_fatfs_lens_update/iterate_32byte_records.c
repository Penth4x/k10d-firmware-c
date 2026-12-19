/* @k10d iterate_32byte_records @ 0x10539a62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 722 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_0x20_byte_records 0x1053975e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10539b9e) overlaps instruction at (ram,0x10539b9c)
    */

int iterate_32byte_records(void *param_1,int param_2,uint32_t param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uintptr_t sp;
  int *piVar4;
  /* stock frame offsets 0x2e0..0x20: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2e0[2];
    byte abStack_2d8[672];
    int iStack_38;
    uint32_t uStack_34;
    uint uStack_30;
    uint uStack_2c;
    byte* pbStack_28;
    uint uStack_24;
  } frame_;
  piVar4 = (int *)frame_.auStack_2e0;
  do {
    if (*(int *)(param_2 + 0x14) == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      frame_.pbStack_28 = frame_.abStack_2d8;
      iVar2 = validate_and_dispatch_lens_write(param_1, *(uint32_t *)(param_2 + 0x1c), (uint32_t *)&frame_.pbStack_28, &frame_.uStack_2c);
      uVar1 = compute_modulo_10544c28(*(int *)(param_2 + 0x1c) - 1,frame_.uStack_2c);
    }
    else {
      uVar1 = *(uint *)(param_2 + 0x20);
      iVar2 = *(int *)(param_2 + 0x24);
      *piVar4 = (int)&frame_.uStack_2c;
      piVar4[1] = param_2 + 0x20;
      iVar2 = write_block_with_offset_check(param_1,uVar1,iVar2,(int *)&frame_.pbStack_28,(uint32_t *)*piVar4,
                           (uint *)piVar4[1]);
      while (frame_.uStack_2c < *(uint *)(param_2 + 0x24)) {
        *(uint *)(param_2 + 0x24) = *(uint *)(param_2 + 0x24) - frame_.uStack_2c;
      }
      uVar1 = *(int *)(param_2 + 0x24) - 1;
    }
    if (iVar2 != 0) {
      return iVar2;
    }
    if (0x10000 < *(uint *)(param_2 + 0x1c)) {
      return -0x38f;
    }
    frame_.pbStack_28 = frame_.pbStack_28 + uVar1 * 0x20;
    uVar1 = frame_.uStack_2c - uVar1;
LAB_10539b4a:
    do {
      if (*frame_.pbStack_28 != 0xe5) {
        if (*frame_.pbStack_28 == 0) {
          return -2;
        }
        if (frame_.pbStack_28[0xb] == 0xf) {
          if ((*frame_.pbStack_28 & 0x40) == 0) {
            *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
            iVar2 = *(int *)(param_2 + 0x24) + 1;
            if (uVar1 < 2) {
              *(int *)(param_2 + 0x24) = iVar2;
              break;
            }
            *(int *)(param_2 + 0x24) = iVar2;
            uVar1 = uVar1 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_10539b4a;
          }
          uVar3 = (*frame_.pbStack_28 & 0xffffffbf) + 1;
          if (0x15 < uVar3) {
            *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
            iVar2 = *(int *)(param_2 + 0x24) + 1;
            if (uVar1 < 2) {
              *(int *)(param_2 + 0x24) = iVar2;
              break;
            }
            *(int *)(param_2 + 0x24) = iVar2;
            uVar1 = uVar1 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_10539b4a;
          }
          if (uVar1 < uVar3) {
            frame_.iStack_38 = *(int *)(param_2 + 0x20);
            frame_.uStack_34 = *(uint32_t *)(param_2 + 0x24);
            frame_.uStack_30 = uVar3;
            iVar2 = dispatch_param2_command((int)param_1,&frame_.iStack_38,frame_.abStack_2d8);
            if (iVar2 != 0) {
              return iVar2;
            }
            iVar2 = validate_block_sequence(frame_.abStack_2d8,uVar3,&frame_.uStack_24);
            if (iVar2 != 0) {
              *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + frame_.uStack_24;
              *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + frame_.uStack_24;
              break;
            }
            extract_lens_fw_header_fields((int)(frame_.abStack_2d8), (int)(uVar3), (void *)(param_3));
          }
          else {
            iVar2 = validate_block_sequence(frame_.pbStack_28,uVar3,&frame_.uStack_24);
            if (iVar2 != 0) {
              *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + frame_.uStack_24;
              *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + frame_.uStack_24;
              if (uVar1 <= frame_.uStack_24) break;
              uVar1 = uVar1 - frame_.uStack_24;
              frame_.pbStack_28 = frame_.pbStack_28 + frame_.uStack_24 * 0x20;
              goto LAB_10539b4a;
            }
            extract_lens_fw_header_fields((int)(frame_.pbStack_28), (int)(uVar3), (void *)(param_3));
          }
          *(uint *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + uVar3;
          *(uint *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + uVar3;
        }
        else {
          *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
          *(int *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + 1;
          if ((frame_.pbStack_28[0xb] & 8) != 0) {
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_10539b4a;
          }
          extract_lens_fw_header_fields((int)(frame_.pbStack_28), (int)(1), (void *)(param_3));
        }
        return 0;
      }
      *(int *)(param_2 + 0x1c) = *(int *)(param_2 + 0x1c) + 1;
      *(int *)(param_2 + 0x24) = *(int *)(param_2 + 0x24) + 1;
      uVar1 = uVar1 - 1;
      frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}
