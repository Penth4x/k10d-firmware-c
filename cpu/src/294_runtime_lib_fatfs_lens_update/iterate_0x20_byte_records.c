/* @k10d iterate_0x20_byte_records @ 0x1053a314
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 444 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_32_byte_record_stream_10539f74 0x10539f74)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x1053a4ac) overlaps instruction at (ram,0x1053a4aa)
    */

int iterate_0x20_byte_records(void *param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uintptr_t sp;
  int *piVar6;
  /* stock frame offsets 0x2e0..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2e0[2];
    uint8_t auStack_2d8[672];
    uint uStack_38;
    uint uStack_34;
    uint uStack_30;
    uint uStack_2c;
    byte* pbStack_28;
    uint uStack_24;
    uint uStack_20;
    uint8_t tail_[4];
  } frame_;
  piVar6 = (int *)frame_.auStack_2e0;
  uVar5 = 3;
  frame_.uStack_24 = param_2;
  uVar4 = 3;
  do {
    uVar3 = frame_.uStack_24;
    if (param_2 == 0) {
      return -999;
    }
    *piVar6 = (int)&frame_.uStack_2c;
    piVar6[1] = (int)&frame_.uStack_24;
    iVar1 = write_block_with_offset_check(param_1,uVar3,uVar4,(int *)&frame_.pbStack_28,(uint32_t *)*piVar6,
                         (uint *)piVar6[1]);
    if (iVar1 != 0) {
      if (iVar1 == -2) {
        return 0;
      }
      return iVar1;
    }
    for (; frame_.uStack_2c < uVar4; uVar4 = uVar4 - frame_.uStack_2c) {
    }
    if (0x10000 < uVar5) {
      return -0x38f;
    }
    frame_.pbStack_28 = frame_.pbStack_28 + (uVar4 - 1) * 0x20;
    uVar3 = frame_.uStack_2c - (uVar4 - 1);
LAB_1053a3b6:
    do {
      if (*frame_.pbStack_28 != 0xe5) {
        if (*frame_.pbStack_28 == 0) {
          return 0;
        }
        if (frame_.pbStack_28[0xb] == 0xf) {
          if ((*frame_.pbStack_28 & 0x40) == 0) {
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + 1;
            if (uVar3 < 2) break;
            uVar3 = uVar3 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_1053a3b6;
          }
          uVar2 = (*frame_.pbStack_28 & 0xffffffbf) + 1;
          if (0x15 < uVar2) {
            uVar5 = uVar5 + 1;
            uVar4 = uVar4 + 1;
            if (uVar3 < 2) break;
            uVar3 = uVar3 - 1;
            frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
            goto LAB_1053a3b6;
          }
          if (uVar3 < uVar2) {
            frame_.uStack_38 = frame_.uStack_24;
            frame_.uStack_34 = uVar4;
            frame_.uStack_30 = uVar2;
            iVar1 = dispatch_param2_command((int)param_1,(int *)&frame_.uStack_38,frame_.auStack_2d8);
            if (iVar1 != 0) {
              return iVar1;
            }
            iVar1 = validate_block_sequence(frame_.auStack_2d8,frame_.uStack_30,&frame_.uStack_20);
            if (iVar1 != 0) {
              uVar5 = uVar5 + frame_.uStack_20;
              uVar4 = uVar4 + frame_.uStack_20;
              break;
            }
          }
          else {
            iVar1 = validate_block_sequence(frame_.pbStack_28,uVar2,&frame_.uStack_20);
            if (iVar1 != 0) {
              uVar5 = uVar5 + frame_.uStack_20;
              uVar4 = uVar4 + frame_.uStack_20;
              if (uVar3 <= frame_.uStack_20) break;
              uVar3 = uVar3 - frame_.uStack_20;
              frame_.pbStack_28 = frame_.pbStack_28 + frame_.uStack_20 * 0x20;
              goto LAB_1053a3b6;
            }
          }
        }
        else if ((frame_.pbStack_28[0xb] & 8) != 0) {
          uVar5 = uVar5 + 1;
          if (uVar3 < 2) {
            uVar4 = uVar4 + 1;
            break;
          }
          uVar4 = uVar4 + 1;
          uVar3 = uVar3 - 1;
          frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
          goto LAB_1053a3b6;
        }
        return -0x27;
      }
      uVar5 = uVar5 + 1;
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 - 1;
      frame_.pbStack_28 = frame_.pbStack_28 + 0x20;
    } while (uVar3 != 0);
  } while( true );
}
