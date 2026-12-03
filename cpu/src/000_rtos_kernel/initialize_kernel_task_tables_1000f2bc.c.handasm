/* @k10d initialize_kernel_task_tables_1000f2bc @ 0x1000f2bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_kernel_task_tables_1000f2bc(int *param_1)

{
  short sVar1;
  short *r0_in;
  code *pcVar2;
  void *puVar3;
  int iVar4;
  int r3_in;
  uint uVar5;
  uint32_t uVar6;
  int caller_r8;
  int iVar7;
  short *psVar8;
  int caller_r14;
  
  do {
    iVar4 = *param_1;
    *(uint32_t *)(caller_r14 + -0x5c) = 0;
    *(uint32_t *)(iVar4 + r3_in) = 0;
    r3_in = r3_in + 0x18;
    sVar1 = *r0_in;
    caller_r8 = caller_r8 + 1;
    *(int *)(caller_r14 + -0x74) = (int)sVar1;
  } while (caller_r8 < sVar1);
  *(short **)(caller_r14 + -0x68) = &DAT_10011d1c/*ROM*/;
  iVar4 = 0;
  if (0 < DAT_10011d1c/*ROM*/) {
    iVar7 = 0;
    *(uint32_t **)(caller_r14 + -0x88) = &DAT_10011cc0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x58) = &DAT_10011c88/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x80) = 0xffff57ff;
    do {
      psVar8 = (short *)(**(int **)(caller_r14 + -0x88) + iVar7);
      sVar1 = *psVar8;
      pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x58);
      *(code **)(caller_r14 + -0x60) = pcVar2;
      uVar5 = (*pcVar2)((int)sVar1,psVar8 + 2);
      if (uVar5 != 0) {
        psVar8 = (short *)(**(int **)(caller_r14 + -0x88) + iVar7);
        *(short **)(caller_r14 + -0x70) = psVar8;
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x80),(int)*psVar8);
      }
      iVar7 = iVar7 + 0x10;
      *(int *)(caller_r14 + -0x6c) = iVar7;
      iVar4 = iVar4 + 1;
    } while (iVar4 < **(short **)(caller_r14 + -0x68));
  }
  _DAT_6a000030 = 0x6a000000;
  iVar4 = 1;
  iVar7 = 0;
  do {
    *(int *)(iVar7 + 0x6a000000) = iVar7 + 0x6a000000;
    *(int *)(iVar7 + 0x6a000008) = iVar7 + 0x6a000008;
    *(int *)(iVar7 + 0x6a000010) = iVar7 + 0x6a000010;
    iVar4 = iVar4 + -1;
    iVar7 = iVar7 + 0x18;
  } while (-1 < iVar4);
  iVar7 = 0;
  iVar4 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar4;
  if (0 < iVar4) {
    iVar4 = 0;
    do {
      puVar3 = (char*)PTR_DAT_10011cbc + iVar4;
      *(void **)(caller_r14 + -0x80) = puVar3;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar6 = *(uint32_t *)((char*)puVar3 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar2 = *(code **)((char*)puVar3 + 8);
      iVar4 = iVar4 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar2;
      (*pcVar2)(uVar6);
      iVar7 = iVar7 + 1;
    } while (iVar7 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
