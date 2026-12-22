/* @k10d process_32_byte_record_stream_10539f70 @ 0x10539f70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 296 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_32_byte_record_stream_10539d34 0x10539d34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fatfs_dir_ops.h"
/* WARNING: Instruction at (ram,0x1053a096) overlaps instruction at (ram,0x1053a094)
    */

int process_32_byte_record_stream_10539f70(void *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x2f8..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2f8[2];
    byte abStack_2f0[672];
    uint uStack_50;
    uint uStack_4c;
    uint uStack_48;
    uint uStack_44;
    uint uStack_40;
    uint uStack_3c;
    int iStack_38;
    uint uStack_34;
    byte* pbStack_30;
    uint uStack_2c;
    uint uStack_28;
  } frame_;
  piVar6 = (int *)frame_.auStack_2f8;
  frame_.uStack_3c = 0;
  frame_.uStack_40 = 0;
  frame_.uStack_44 = 0;
  uVar3 = 1;
  if (param_2 != *(uint *)((int)param_1 + 0x28)) {
    uVar3 = 3;
  }
  frame_.uStack_2c = param_2;
  uVar4 = uVar3;
  do {
    uVar1 = frame_.uStack_2c;
    if (param_2 == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      frame_.pbStack_30 = frame_.abStack_2f0;
      frame_.iStack_38 = validate_and_dispatch_lens_write(param_1, uVar4, (uint32_t *)&frame_.pbStack_30, &frame_.uStack_34);
      uVar1 = compute_modulo_10544c28(uVar4 - 1,frame_.uStack_34);
    }
    else {
      *piVar6 = (int)&frame_.uStack_34;
      piVar6[1] = (int)&frame_.uStack_2c;
      frame_.iStack_38 = write_block_with_offset_check(param_1,uVar1,uVar3,(int *)&frame_.pbStack_30,(uint32_t *)*piVar6,
                               (uint *)piVar6[1]);
      for (; frame_.uStack_34 < uVar3; uVar3 = uVar3 - frame_.uStack_34) {
      }
      uVar1 = uVar3 - 1;
    }
    if (frame_.iStack_38 != 0) {
      if (frame_.iStack_38 != -2) {
        return frame_.iStack_38;
      }
code_r0x1053a2ae:
      if (frame_.uStack_44 == 0) {
        if (frame_.uStack_3c == 0) {
          frame_.uStack_3c = uVar4;
        }
        if ((param_2 == 0) &&
           (frame_.uStack_40 + ((*(int *)((int)param_1 + 0x1c) + 1) - uVar4) < param_3[2])) {
          return -0x32a;
        }
        frame_.uStack_44 = frame_.uStack_3c;
        if (0x10001 < param_3[2] + frame_.uStack_3c) {
          return -0x1c;
        }
      }
      *param_3 = param_2;
      param_3[1] = frame_.uStack_44;
      return 0;
    }
    if (0x10000 < uVar4) {
      return -0x38f;
    }
    frame_.pbStack_30 = frame_.pbStack_30 + uVar1 * 0x20;
    uVar1 = frame_.uStack_34 - uVar1;
LAB_1053a07c:
    do {
      if (*frame_.pbStack_30 != 0xe5) {
        if (*frame_.pbStack_30 == 0) goto code_r0x1053a2ae;
        if (((frame_.uStack_44 == 0) && (frame_.uStack_3c != 0)) && (param_3[2] <= frame_.uStack_40)) {
          frame_.uStack_44 = frame_.uStack_3c;
        }
        frame_.uStack_3c = 0;
        frame_.uStack_40 = 0;
        if (frame_.pbStack_30[0xb] == 0xf) {
          if ((*frame_.pbStack_30 & 0x40) == 0) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          uVar5 = (*frame_.pbStack_30 & 0xffffffbf) + 1;
          if (0x15 < uVar5) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          if (uVar1 < uVar5) {
            frame_.uStack_50 = frame_.uStack_2c;
            frame_.uStack_4c = uVar3;
            frame_.uStack_48 = uVar5;
            frame_.iStack_38 = dispatch_param2_command((int)param_1,(int *)&frame_.uStack_50,frame_.abStack_2f0);
            if (frame_.iStack_38 != 0) {
              return frame_.iStack_38;
            }
            iVar2 = validate_block_sequence(frame_.abStack_2f0,uVar5,&frame_.uStack_28);
            if (iVar2 != 0) {
              uVar4 = uVar4 + frame_.uStack_28;
              uVar3 = uVar3 + frame_.uStack_28;
              break;
            }
            iVar2 = match_lens_fw_info_fields(param_3,frame_.abStack_2f0,uVar5);
            if (iVar2 == -1) {
              uVar4 = uVar4 + uVar5;
              uVar3 = uVar3 + uVar5;
              break;
            }
            swap_lens_info_fields(frame_.abStack_2f0,uVar5,param_3);
          }
          else {
            frame_.iStack_38 = validate_block_sequence(frame_.pbStack_30,uVar5,&frame_.uStack_28);
            if (frame_.iStack_38 != 0) {
              uVar4 = uVar4 + frame_.uStack_28;
              uVar3 = uVar3 + frame_.uStack_28;
              if (uVar1 <= frame_.uStack_28) break;
              uVar1 = uVar1 - frame_.uStack_28;
              frame_.pbStack_30 = frame_.pbStack_30 + frame_.uStack_28 * 0x20;
              goto LAB_1053a07c;
            }
            iVar2 = match_lens_fw_info_fields(param_3,frame_.pbStack_30,uVar5);
            if (iVar2 == -1) {
              uVar4 = uVar4 + uVar5;
              uVar3 = uVar3 + uVar5;
              if (uVar1 <= uVar5) break;
              uVar1 = uVar1 - uVar5;
              frame_.pbStack_30 = frame_.pbStack_30 + uVar5 * 0x20;
              goto LAB_1053a07c;
            }
            swap_lens_info_fields(frame_.pbStack_30,uVar5,param_3);
          }
        }
        else {
          if ((frame_.pbStack_30[0xb] & 8) != 0) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          uVar5 = 1;
          iVar2 = match_lens_fw_info_fields(param_3,frame_.pbStack_30,1);
          if (iVar2 == -1) {
            uVar4 = uVar4 + 1;
            uVar3 = uVar3 + 1;
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          swap_lens_info_fields(frame_.pbStack_30,1,param_3);
        }
        *param_3 = param_2;
        param_3[1] = uVar4;
        param_3[2] = uVar5;
        return -0x11;
      }
      if (frame_.uStack_3c == 0) {
        frame_.uStack_3c = uVar4;
      }
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 + 1;
      frame_.uStack_40 = frame_.uStack_40 + 1;
      uVar1 = uVar1 - 1;
      frame_.pbStack_30 = frame_.pbStack_30 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}
