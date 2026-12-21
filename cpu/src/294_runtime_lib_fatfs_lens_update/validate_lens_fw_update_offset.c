/* @k10d validate_lens_fw_update_offset @ 0x1053f70a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 468 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after process_buffer_state_transition_1053f676 0x1053f676)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_node_pool.h"
/* WARNING: Removing unreachable block (ram,0x1053f790) */

int validate_lens_fw_update_offset(uint32_t param_1,uint param_2,ushort param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int *piStack_28;
  
  if ((2 < param_3) || (param_4 == (int *)0x0)) {
    return -0x16;
  }
  iVar2 = sdfs_node_pool_get_offset((uint32_t)(param_1), (int *)(&piStack_28));
  if (iVar2 != 0) {
    return iVar2;
  }
  if (*(int *)(*piStack_28 + 8) != 2) {
    return -9;
  }
  *param_4 = piStack_28[7];
  iVar2 = *(int *)(*piStack_28 + 0xc);
  if (*(short *)(*(int *)(iVar2 + 100) + 0xe) != 0) {
    return -6;
  }
  iVar5 = 0;
  if (param_3 == 0) {
    uVar7 = 0;
  }
  else if (param_3 == 2) {
    uVar7 = piStack_28[4];
  }
  else {
    uVar7 = piStack_28[7];
  }
  uVar1 = uVar7 + param_2;
  if ((int)param_2 < 0) {
    if (uVar7 < uVar1) {
      iVar5 = -0x1d;
      goto LAB_1053f8c8;
    }
  }
  else if (-uVar7 - 1 < param_2) {
    iVar5 = -0x1d;
    goto LAB_1053f8c8;
  }
  if ((uint)piStack_28[4] < uVar1) {
    piStack_28[8] = piStack_28[6];
  }
  else if (*(uint *)(iVar2 + 0x10) < uVar1) {
    uVar7 = unsigned_divide(uVar1 - 1,*(uint *)(iVar2 + 0x10));
    if (piStack_28[0xb] == 0) {
      iVar5 = dispatch_lens_fw_update_step_1053d2bc(iVar2,piStack_28[5],uVar7,(uint *)(piStack_28 + 8));
    }
    else if (uVar7 < (uint)piStack_28[10]) {
      iVar3 = 0;
      iVar6 = piStack_28[0xb];
      iVar4 = 0;
      for (iVar2 = 0; iVar2 < 0x40; iVar2 = iVar2 + 8) {
        if (uVar7 < (uint)(*(int *)(iVar6 + iVar2 + 4) + iVar3)) {
          piStack_28[8] = *(int *)(iVar4 * 8 + iVar6) + (uVar7 - iVar3);
          iVar5 = 0;
          break;
        }
        iVar3 = iVar3 + *(int *)(iVar6 + iVar2 + 4);
        iVar4 = iVar4 + 1;
      }
    }
    else {
      iVar5 = dispatch_lens_fw_update_step_1053d2bc(iVar2,piStack_28[0xc],uVar7 - piStack_28[10],(uint *)(piStack_28 + 8));
    }
    if (iVar5 != 0) goto LAB_1053f8c8;
  }
  else {
    piStack_28[8] = piStack_28[5];
  }
  piStack_28[7] = uVar1;
LAB_1053f8c8:
  *param_4 = piStack_28[7];
  return iVar5;
}
