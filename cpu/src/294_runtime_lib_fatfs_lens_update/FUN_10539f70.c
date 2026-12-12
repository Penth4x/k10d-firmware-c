/* @k10d FUN_10539f70 @ 0x10539f70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 296 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_32_byte_record_stream_10539d34 0x10539d34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x1053a096) overlaps instruction at (ram,0x1053a094)
    */

int FUN_10539f70(void *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uintptr_t sp;
  int *piVar6;
  uint8_t auStack_2f8 [8];
  byte abStack_2f0 [672];
  uint uStack_50;
  uint uStack_4c;
  uint uStack_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  int iStack_38;
  uint uStack_34;
  byte *pbStack_30;
  uint uStack_2c;
  uint uStack_28;
  
  piVar6 = (int *)auStack_2f8;
  uStack_3c = 0;
  uStack_40 = 0;
  uStack_44 = 0;
  uVar3 = 1;
  if (param_2 != *(uint *)((int)param_1 + 0x28)) {
    uVar3 = 3;
  }
  uStack_2c = param_2;
  uVar4 = uVar3;
  do {
    uVar1 = uStack_2c;
    if (param_2 == 0) {
      if ((*(uint *)((int)param_1 + 0x48) & 3) == 0) {
        return -999;
      }
      pbStack_30 = abStack_2f0;
      iStack_38 = validate_and_dispatch_lens_write(param_1,uVar4,&pbStack_30,&uStack_34);
      uVar1 = compute_modulo_10544c28(uVar4 - 1,uStack_34);
    }
    else {
      *piVar6 = (int)&uStack_34;
      piVar6[1] = (int)&uStack_2c;
      iStack_38 = write_block_with_offset_check(param_1,uVar1,uVar3,(int *)&pbStack_30,(uint32_t *)*piVar6,
                               (uint *)piVar6[1]);
      for (; uStack_34 < uVar3; uVar3 = uVar3 - uStack_34) {
      }
      uVar1 = uVar3 - 1;
    }
    if (iStack_38 != 0) {
      if (iStack_38 != -2) {
        return iStack_38;
      }
code_r0x1053a2ae:
      if (uStack_44 == 0) {
        if (uStack_3c == 0) {
          uStack_3c = uVar4;
        }
        if ((param_2 == 0) &&
           (uStack_40 + ((*(int *)((int)param_1 + 0x1c) + 1) - uVar4) < param_3[2])) {
          return -0x32a;
        }
        uStack_44 = uStack_3c;
        if (0x10001 < param_3[2] + uStack_3c) {
          return -0x1c;
        }
      }
      *param_3 = param_2;
      param_3[1] = uStack_44;
      return 0;
    }
    if (0x10000 < uVar4) {
      return -0x38f;
    }
    pbStack_30 = pbStack_30 + uVar1 * 0x20;
    uVar1 = uStack_34 - uVar1;
LAB_1053a07c:
    do {
      if (*pbStack_30 != 0xe5) {
        if (*pbStack_30 == 0) goto code_r0x1053a2ae;
        if (((uStack_44 == 0) && (uStack_3c != 0)) && (param_3[2] <= uStack_40)) {
          uStack_44 = uStack_3c;
        }
        uStack_3c = 0;
        uStack_40 = 0;
        if (pbStack_30[0xb] == 0xf) {
          if ((*pbStack_30 & 0x40) == 0) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            pbStack_30 = pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          uVar5 = (*pbStack_30 & 0xffffffbf) + 1;
          if (0x15 < uVar5) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            pbStack_30 = pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          if (uVar1 < uVar5) {
            uStack_50 = uStack_2c;
            uStack_4c = uVar3;
            uStack_48 = uVar5;
            iStack_38 = dispatch_param2_command((int)param_1,(int *)&uStack_50,abStack_2f0);
            if (iStack_38 != 0) {
              return iStack_38;
            }
            iVar2 = validate_block_sequence(abStack_2f0,uVar5,&uStack_28);
            if (iVar2 != 0) {
              uVar4 = uVar4 + uStack_28;
              uVar3 = uVar3 + uStack_28;
              break;
            }
            iVar2 = match_lens_fw_info_fields(param_3,abStack_2f0,uVar5);
            if (iVar2 == -1) {
              uVar4 = uVar4 + uVar5;
              uVar3 = uVar3 + uVar5;
              break;
            }
            swap_lens_info_fields(abStack_2f0,uVar5,param_3);
          }
          else {
            iStack_38 = validate_block_sequence(pbStack_30,uVar5,&uStack_28);
            if (iStack_38 != 0) {
              uVar4 = uVar4 + uStack_28;
              uVar3 = uVar3 + uStack_28;
              if (uVar1 <= uStack_28) break;
              uVar1 = uVar1 - uStack_28;
              pbStack_30 = pbStack_30 + uStack_28 * 0x20;
              goto LAB_1053a07c;
            }
            iVar2 = match_lens_fw_info_fields(param_3,pbStack_30,uVar5);
            if (iVar2 == -1) {
              uVar4 = uVar4 + uVar5;
              uVar3 = uVar3 + uVar5;
              if (uVar1 <= uVar5) break;
              uVar1 = uVar1 - uVar5;
              pbStack_30 = pbStack_30 + uVar5 * 0x20;
              goto LAB_1053a07c;
            }
            swap_lens_info_fields(pbStack_30,uVar5,param_3);
          }
        }
        else {
          if ((pbStack_30[0xb] & 8) != 0) {
            uVar4 = uVar4 + 1;
            if (uVar1 < 2) {
              uVar3 = uVar3 + 1;
              break;
            }
            uVar3 = uVar3 + 1;
            uVar1 = uVar1 - 1;
            pbStack_30 = pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          uVar5 = 1;
          iVar2 = match_lens_fw_info_fields(param_3,pbStack_30,1);
          if (iVar2 == -1) {
            uVar4 = uVar4 + 1;
            uVar3 = uVar3 + 1;
            if (uVar1 < 2) break;
            uVar1 = uVar1 - 1;
            pbStack_30 = pbStack_30 + 0x20;
            goto LAB_1053a07c;
          }
          swap_lens_info_fields(pbStack_30,1,param_3);
        }
        *param_3 = param_2;
        param_3[1] = uVar4;
        param_3[2] = uVar5;
        return -0x11;
      }
      if (uStack_3c == 0) {
        uStack_3c = uVar4;
      }
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 + 1;
      uStack_40 = uStack_40 + 1;
      uVar1 = uVar1 - 1;
      pbStack_30 = pbStack_30 + 0x20;
    } while (uVar1 != 0);
  } while( true );
}
