/* @k10d initialize_kernel_task_tables_1000f2a2 @ 0x1000f2a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_kernel_task_tables_1000f2a2(void)

{
  short sVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  void *puVar5;
  uint32_t *puVar6;
  uint uVar7;
  uint32_t uVar8;
  int iVar9;
  short *psVar10;
  int caller_r14;
  
  iVar9 = 0;
  iVar3 = (int)DAT_10011d36/*ROM*/;
  *(int *)(caller_r14 + -0x44) = iVar3;
  if (0 < iVar3) {
    iVar3 = 0;
    do {
      puVar6 = (uint32_t *)(DAT_10011cf0/*ROM*/ + iVar3);
      *(uint32_t *)(caller_r14 + -0x5c) = 0;
      *puVar6 = 0;
      iVar3 = iVar3 + 0x18;
      iVar9 = iVar9 + 1;
      iVar4 = (int)DAT_10011d36/*ROM*/;
      *(int *)(caller_r14 + -0x74) = iVar4;
    } while (iVar9 < iVar4);
  }
  *(short **)(caller_r14 + -0x68) = &DAT_10011d1c/*ROM*/;
  iVar3 = 0;
  if (0 < DAT_10011d1c/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -0x88) = &DAT_10011cc0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x58) = &DAT_10011c88/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x80) = 0xffff57ff;
    do {
      psVar10 = (short *)(**(int **)(caller_r14 + -0x88) + iVar9);
      sVar1 = *psVar10;
      pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x58);
      *(code **)(caller_r14 + -0x60) = pcVar2;
      uVar7 = (*pcVar2)((int)sVar1,psVar10 + 2);
      if (uVar7 != 0) {
        psVar10 = (short *)(**(int **)(caller_r14 + -0x88) + iVar9);
        *(short **)(caller_r14 + -0x70) = psVar10;
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar7 & *(uint *)(caller_r14 + -0x80),(int)*psVar10);
      }
      iVar9 = iVar9 + 0x10;
      *(int *)(caller_r14 + -0x6c) = iVar9;
      iVar3 = iVar3 + 1;
    } while (iVar3 < **(short **)(caller_r14 + -0x68));
  }
  _DAT_6a000030 = 0x6a000000;
  iVar3 = 1;
  iVar9 = 0;
  do {
    *(int *)(iVar9 + 0x6a000000) = iVar9 + 0x6a000000;
    *(int *)(iVar9 + 0x6a000008) = iVar9 + 0x6a000008;
    *(int *)(iVar9 + 0x6a000010) = iVar9 + 0x6a000010;
    iVar3 = iVar3 + -1;
    iVar9 = iVar9 + 0x18;
  } while (-1 < iVar3);
  iVar9 = 0;
  iVar3 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar3;
  if (0 < iVar3) {
    iVar3 = 0;
    do {
      puVar5 = (char*)PTR_DAT_10011cbc + iVar3;
      *(void **)(caller_r14 + -0x80) = puVar5;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar8 = *(uint32_t *)((char*)puVar5 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar2 = *(code **)((char*)puVar5 + 8);
      iVar3 = iVar3 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar2;
      (*pcVar2)(uVar8);
      iVar9 = iVar9 + 1;
    } while (iVar9 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
