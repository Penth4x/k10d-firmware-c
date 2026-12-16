/* @k10d build_backslash_separated_path @ 0x1053ed6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 294 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_alphanumeric_string 0x1053ecf2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int build_backslash_separated_path(int param_1,int param_2,char *param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  uintptr_t sp;
  /* stock frame offsets 0x2e0..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_2e0[16];
    uint8_t auStack_2d0[672];
    uint8_t* puStack_30;
    int iStack_2c;
    uint uStack_28;
  } frame_;
  iVar1 = count_string_bytes((char *)(param_1 + 1));
  if (param_4 < iVar1 + 2U) {
    iVar2 = -0x4e;
  }
  else {
    copy_null_terminated_string(param_3,(void *)(param_1 + 1));
    param_3[iVar1] = ':';
    iVar2 = iVar1 + 1;
    param_3[iVar2] = '\0';
    piVar3 = *(int **)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0x10);
    if (piVar3 == (int *)0x0) {
      param_3[iVar2] = '\\';
      iVar2 = iVar1 + 2;
      param_3[iVar2] = '\0';
    }
    else {
      for (; piVar3 != (int *)0x0; piVar3 = (int *)piVar3[5]) {
        iVar1 = dispatch_param2_command(param_1,piVar3,frame_.auStack_2d0);
        if (iVar1 != 0) {
          return iVar1;
        }
        frame_.puStack_30 = frame_.auStack_2d0;
        iVar1 = validate_block_sequence(frame_.auStack_2d0,piVar3[2],&frame_.uStack_28);
        if (iVar1 != 0) {
          return -0x38f;
        }
        if (param_4 < iVar2 + 2U) {
          return -0x4e;
        }
        param_3[iVar2] = '\\';
        param_3[iVar2 + 1] = '\0';
        append_dot_to_buffer(frame_.auStack_2d0 + (piVar3[2] + -1) * 0x20,frame_.acStack_2e0);
        frame_.iStack_2c = count_string_bytes(frame_.acStack_2e0);
        frame_.iStack_2c = iVar2 + 1 + frame_.iStack_2c;
        if (param_4 < frame_.iStack_2c + 1U) {
          return -0x4e;
        }
        copy_string_to_buffer(param_3,frame_.acStack_2e0);
        iVar2 = frame_.iStack_2c;
      }
    }
  }
  return iVar2;
}
