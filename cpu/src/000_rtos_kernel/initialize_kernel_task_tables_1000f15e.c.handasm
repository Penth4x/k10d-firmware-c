/* @k10d initialize_kernel_task_tables_1000f15e @ 0x1000f15e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_kernel_task_tables_1000f15e(void)

{
  short sVar1;
  int iVar2;
  code *pcVar3;
  int iVar4;
  void *puVar5;
  uint uVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t *puVar9;
  short *psVar10;
  int caller_r14;
  
  iVar8 = 0;
  if (0 < DAT_10011d3a/*ROM*/) {
    iVar2 = 0;
    do {
      iVar8 = iVar8 + 1;
      *(uint16_t *)(DAT_10011cf8/*ROM*/ + iVar2) = 0xfffe;
      iVar2 = iVar2 + 0x20;
    } while (iVar8 < DAT_10011d3a/*ROM*/);
  }
  *(short **)(caller_r14 + -0x5c) = &DAT_10011d20/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d20/*ROM*/) {
    iVar2 = 0;
    *(uint32_t **)(caller_r14 + -0x2c) = &DAT_10011c90/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x40) = 0xffff5fff;
    do {
      uVar6 = (*(code *)**(uint32_t **)(caller_r14 + -0x2c))
                        ((int)*(short *)(DAT_10011cc8/*ROM*/ + iVar2),(short *)(DAT_10011cc8/*ROM*/ + iVar2) + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x40),(int)*(short *)(DAT_10011cc8/*ROM*/ + iVar2));
      }
      iVar2 = iVar2 + 0x14;
      sVar1 = **(short **)(caller_r14 + -0x5c);
      iVar8 = iVar8 + 1;
      *(int *)(caller_r14 + -0x88) = (int)sVar1;
    } while (iVar8 < sVar1);
  }
  iVar2 = 0;
  iVar8 = (int)DAT_10011d38/*ROM*/;
  *(int *)(caller_r14 + -0x4c) = iVar8;
  if (0 < iVar8) {
    iVar8 = 0;
    do {
      puVar9 = (uint32_t *)(DAT_10011cf4/*ROM*/ + iVar8);
      *(uint32_t *)(caller_r14 + -100) = 0;
      *puVar9 = 0;
      iVar8 = iVar8 + 0x1c;
      *(int *)(caller_r14 + -0x7c) = iVar8;
      iVar2 = iVar2 + 1;
    } while (iVar2 < DAT_10011d38/*ROM*/);
  }
  *(short **)(caller_r14 + -0x44) = &DAT_10011d1e/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d1e/*ROM*/) {
    *(uint32_t *)(caller_r14 + -0x84) = 0;
    *(uint32_t **)(caller_r14 + -0x4c) = &DAT_10011cc4/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x54) = &DAT_10011c8c/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x50) = 0xffffb1ff;
    do {
      psVar10 = (short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84));
      uVar6 = (*(code *)**(uint32_t **)(caller_r14 + -0x54))((int)*psVar10,psVar10 + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x50),
                     (int)*(short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84)));
      }
      iVar2 = *(int *)(caller_r14 + -0x84) + 0x18;
      *(int *)(caller_r14 + -0x68) = iVar2;
      *(int *)(caller_r14 + -0x84) = iVar2;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x44));
  }
  iVar2 = 0;
  iVar8 = (int)DAT_10011d36/*ROM*/;
  *(int *)(caller_r14 + -0x44) = iVar8;
  if (0 < iVar8) {
    iVar8 = 0;
    do {
      puVar9 = (uint32_t *)(DAT_10011cf0/*ROM*/ + iVar8);
      *(uint32_t *)(caller_r14 + -0x5c) = 0;
      *puVar9 = 0;
      iVar8 = iVar8 + 0x18;
      iVar2 = iVar2 + 1;
      iVar4 = (int)DAT_10011d36/*ROM*/;
      *(int *)(caller_r14 + -0x74) = iVar4;
    } while (iVar2 < iVar4);
  }
  *(short **)(caller_r14 + -0x68) = &DAT_10011d1c/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d1c/*ROM*/) {
    iVar2 = 0;
    *(uint32_t **)(caller_r14 + -0x88) = &DAT_10011cc0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x58) = &DAT_10011c88/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x80) = 0xffff57ff;
    do {
      psVar10 = (short *)(**(int **)(caller_r14 + -0x88) + iVar2);
      sVar1 = *psVar10;
      pcVar3 = (code *)**(uint32_t **)(caller_r14 + -0x58);
      *(code **)(caller_r14 + -0x60) = pcVar3;
      uVar6 = (*pcVar3)((int)sVar1,psVar10 + 2);
      if (uVar6 != 0) {
        psVar10 = (short *)(**(int **)(caller_r14 + -0x88) + iVar2);
        *(short **)(caller_r14 + -0x70) = psVar10;
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x80),(int)*psVar10);
      }
      iVar2 = iVar2 + 0x10;
      *(int *)(caller_r14 + -0x6c) = iVar2;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x68));
  }
  _DAT_6a000030 = 0x6a000000;
  iVar8 = 1;
  iVar2 = 0;
  do {
    *(int *)(iVar2 + 0x6a000000) = iVar2 + 0x6a000000;
    *(int *)(iVar2 + 0x6a000008) = iVar2 + 0x6a000008;
    *(int *)(iVar2 + 0x6a000010) = iVar2 + 0x6a000010;
    iVar8 = iVar8 + -1;
    iVar2 = iVar2 + 0x18;
  } while (-1 < iVar8);
  iVar2 = 0;
  iVar8 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar8;
  if (0 < iVar8) {
    iVar8 = 0;
    do {
      puVar5 = (char*)PTR_DAT_10011cbc + iVar8;
      *(void **)(caller_r14 + -0x80) = puVar5;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar7 = *(uint32_t *)((char*)puVar5 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar3 = *(code **)((char*)puVar5 + 8);
      iVar8 = iVar8 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar3;
      (*pcVar3)(uVar7);
      iVar2 = iVar2 + 1;
    } while (iVar2 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
