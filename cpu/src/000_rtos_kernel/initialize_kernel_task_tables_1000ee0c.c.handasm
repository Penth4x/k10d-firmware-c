/* @k10d initialize_kernel_task_tables_1000ee0c @ 0x1000ee0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_kernel_task_tables_1000ee0c(void)

{
  short sVar1;
  code *pcVar2;
  int iVar3;
  void *puVar4;
  int iVar5;
  uint uVar6;
  uint32_t uVar7;
  short *psVar8;
  int iVar9;
  uint16_t *puVar10;
  uint32_t *puVar11;
  int caller_r14;
  
  iVar9 = 0;
  if (0 < DAT_10011d46/*ROM*/) {
    iVar5 = 0;
    do {
      iVar9 = iVar9 + 1;
      *(uint16_t *)(DAT_10011d10/*ROM*/ + iVar5) = 0xfffe;
      iVar5 = iVar5 + 0xc;
    } while (iVar9 < DAT_10011d46/*ROM*/);
  }
  iVar9 = 0;
  if (0 < DAT_10011d2c/*ROM*/) {
    iVar5 = 0;
    *(uint32_t **)(caller_r14 + -0x38) = &DAT_10011ca8/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x18) = 0xffffd7ff;
    do {
      uVar6 = (*(code *)**(uint32_t **)(caller_r14 + -0x38))
                        ((int)*(short *)(DAT_10011ce0/*ROM*/ + iVar5),(short *)(DAT_10011ce0/*ROM*/ + iVar5) + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x18),(int)*(short *)(DAT_10011ce0/*ROM*/ + iVar5));
      }
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0xc;
    } while (iVar9 < DAT_10011d2c/*ROM*/);
  }
  iVar9 = 0;
  if (0 < DAT_10011d44/*ROM*/) {
    iVar5 = 0;
    do {
      *(uint16_t *)(DAT_10011d0c/*ROM*/ + iVar5) = 0xfffe;
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0x1c;
    } while (iVar9 < DAT_10011d44/*ROM*/);
  }
  *(short **)(caller_r14 + -0x6c) = &DAT_10011d2a/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d2a/*ROM*/) {
    iVar5 = 0;
    *(uint32_t *)(caller_r14 + -0x14) = 0xffffcfff;
    do {
      uVar6 = (*DAT_10011ca4/*ROM*/)((int)*(short *)(DAT_10011cdc/*ROM*/ + iVar5),
                              (short *)(DAT_10011cdc/*ROM*/ + iVar5) + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x14),(int)*(short *)(DAT_10011cdc/*ROM*/ + iVar5));
      }
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0x10;
    } while (iVar9 < **(short **)(caller_r14 + -0x6c));
  }
  iVar9 = 0;
  if (0 < DAT_10011d42/*ROM*/) {
    iVar5 = 0;
    do {
      *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar5) = 0xfffe;
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0x10;
    } while (iVar9 < DAT_10011d42/*ROM*/);
  }
  *(short **)(caller_r14 + -0x70) = &DAT_10011d28/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d28/*ROM*/) {
    iVar5 = 0;
    *(uint32_t *)(caller_r14 + -0x10) = 0xffffc3ff;
    do {
      uVar6 = (*DAT_10011ca0/*ROM*/)((int)*(short *)(DAT_10011cd8/*ROM*/ + iVar5),
                              (short *)(DAT_10011cd8/*ROM*/ + iVar5) + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x10),(int)*(short *)(DAT_10011cd8/*ROM*/ + iVar5));
      }
      iVar5 = iVar5 + 0xc;
      iVar9 = iVar9 + 1;
    } while (iVar9 < **(short **)(caller_r14 + -0x70));
  }
  iVar9 = 0;
  if (0 < DAT_10011d40/*ROM*/) {
    iVar5 = 0;
    do {
      iVar9 = iVar9 + 1;
      *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar5) = 0xfffe;
      iVar5 = iVar5 + 0xe;
    } while (iVar9 < DAT_10011d40/*ROM*/);
  }
  *(short **)(caller_r14 + -0x60) = &DAT_10011d26/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d26/*ROM*/) {
    iVar5 = 0;
    *(uint32_t *)(caller_r14 + -0xc) = 0xffff7fff;
    do {
      uVar6 = (*DAT_10011c9c/*ROM*/)((int)*(short *)(DAT_10011cd4/*ROM*/ + iVar5),
                              (short *)(DAT_10011cd4/*ROM*/ + iVar5) + 1);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0xc),(int)*(short *)(DAT_10011cd4/*ROM*/ + iVar5));
      }
      iVar5 = iVar5 + 6;
      iVar9 = iVar9 + 1;
    } while (iVar9 < **(short **)(caller_r14 + -0x60));
  }
  iVar9 = 0;
  if (0 < DAT_10011d3e/*ROM*/) {
    iVar5 = 0;
    do {
      *(uint16_t *)(DAT_10011d00/*ROM*/ + iVar5) = 0xfffe;
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0x24;
    } while (iVar9 < DAT_10011d3e/*ROM*/);
  }
  iVar9 = 0;
  if (0 < DAT_10011d24/*ROM*/) {
    iVar5 = 0;
    *(uint32_t **)(caller_r14 + -0x7c) = &DAT_10011cd0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x34) = &DAT_10011c98/*ROM*/;
    *(uint32_t *)(caller_r14 + -8) = 0xffff77ff;
    do {
      psVar8 = (short *)(**(int **)(caller_r14 + -0x7c) + iVar5);
      uVar6 = (*(code *)**(uint32_t **)(caller_r14 + -0x34))((int)*psVar8,psVar8 + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -8),
                     (int)*(short *)(**(int **)(caller_r14 + -0x7c) + iVar5));
      }
      iVar5 = iVar5 + 0x14;
      iVar3 = (int)DAT_10011d24/*ROM*/;
      iVar9 = iVar9 + 1;
      *(int *)(caller_r14 + -0x84) = iVar3;
    } while (iVar9 < iVar3);
  }
  iVar9 = 0;
  if (0 < DAT_10011d3c/*ROM*/) {
    iVar5 = 0;
    do {
      puVar10 = (uint16_t *)(DAT_10011cfc/*ROM*/ + iVar5);
      iVar5 = iVar5 + 0x18;
      *puVar10 = 0xfffe;
      iVar9 = iVar9 + 1;
    } while (iVar9 < DAT_10011d3c/*ROM*/);
  }
  *(short **)(caller_r14 + -0x74) = &DAT_10011d22/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d22/*ROM*/) {
    iVar5 = 0;
    *(uint32_t **)(caller_r14 + -100) = &DAT_10011ccc/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x30) = &LAB_10011c94;
    *(uint32_t *)(caller_r14 + -4) = 0xffffbbff;
    do {
      psVar8 = (short *)(**(int **)(caller_r14 + -100) + iVar5);
      sVar1 = *psVar8;
      pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x30);
      *(code **)(caller_r14 + -0x78) = pcVar2;
      uVar6 = (*pcVar2)((int)sVar1,psVar8 + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -4),
                     (int)*(short *)(**(int **)(caller_r14 + -100) + iVar5));
      }
      iVar5 = iVar5 + 0x14;
      iVar9 = iVar9 + 1;
    } while (iVar9 < **(short **)(caller_r14 + -0x74));
  }
  iVar9 = 0;
  if (0 < DAT_10011d3a/*ROM*/) {
    iVar5 = 0;
    do {
      iVar9 = iVar9 + 1;
      *(uint16_t *)(DAT_10011cf8/*ROM*/ + iVar5) = 0xfffe;
      iVar5 = iVar5 + 0x20;
    } while (iVar9 < DAT_10011d3a/*ROM*/);
  }
  *(short **)(caller_r14 + -0x5c) = &DAT_10011d20/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d20/*ROM*/) {
    iVar5 = 0;
    *(uint32_t **)(caller_r14 + -0x2c) = &DAT_10011c90/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x40) = 0xffff5fff;
    do {
      uVar6 = (*(code *)**(uint32_t **)(caller_r14 + -0x2c))
                        ((int)*(short *)(DAT_10011cc8/*ROM*/ + iVar5),(short *)(DAT_10011cc8/*ROM*/ + iVar5) + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x40),(int)*(short *)(DAT_10011cc8/*ROM*/ + iVar5));
      }
      iVar5 = iVar5 + 0x14;
      sVar1 = **(short **)(caller_r14 + -0x5c);
      iVar9 = iVar9 + 1;
      *(int *)(caller_r14 + -0x88) = (int)sVar1;
    } while (iVar9 < sVar1);
  }
  iVar5 = 0;
  iVar9 = (int)DAT_10011d38/*ROM*/;
  *(int *)(caller_r14 + -0x4c) = iVar9;
  if (0 < iVar9) {
    iVar9 = 0;
    do {
      puVar11 = (uint32_t *)(DAT_10011cf4/*ROM*/ + iVar9);
      *(uint32_t *)(caller_r14 + -100) = 0;
      *puVar11 = 0;
      iVar9 = iVar9 + 0x1c;
      *(int *)(caller_r14 + -0x7c) = iVar9;
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_10011d38/*ROM*/);
  }
  *(short **)(caller_r14 + -0x44) = &DAT_10011d1e/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d1e/*ROM*/) {
    *(uint32_t *)(caller_r14 + -0x84) = 0;
    *(uint32_t **)(caller_r14 + -0x4c) = &DAT_10011cc4/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x54) = &DAT_10011c8c/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x50) = 0xffffb1ff;
    do {
      psVar8 = (short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84));
      uVar6 = (*(code *)**(uint32_t **)(caller_r14 + -0x54))((int)*psVar8,psVar8 + 2);
      if (uVar6 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x50),
                     (int)*(short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84)));
      }
      iVar5 = *(int *)(caller_r14 + -0x84) + 0x18;
      *(int *)(caller_r14 + -0x68) = iVar5;
      *(int *)(caller_r14 + -0x84) = iVar5;
      iVar9 = iVar9 + 1;
    } while (iVar9 < **(short **)(caller_r14 + -0x44));
  }
  iVar5 = 0;
  iVar9 = (int)DAT_10011d36/*ROM*/;
  *(int *)(caller_r14 + -0x44) = iVar9;
  if (0 < iVar9) {
    iVar9 = 0;
    do {
      puVar11 = (uint32_t *)(DAT_10011cf0/*ROM*/ + iVar9);
      *(uint32_t *)(caller_r14 + -0x5c) = 0;
      *puVar11 = 0;
      iVar9 = iVar9 + 0x18;
      iVar5 = iVar5 + 1;
      iVar3 = (int)DAT_10011d36/*ROM*/;
      *(int *)(caller_r14 + -0x74) = iVar3;
    } while (iVar5 < iVar3);
  }
  *(short **)(caller_r14 + -0x68) = &DAT_10011d1c/*ROM*/;
  iVar9 = 0;
  if (0 < DAT_10011d1c/*ROM*/) {
    iVar5 = 0;
    *(uint32_t **)(caller_r14 + -0x88) = &DAT_10011cc0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x58) = &DAT_10011c88/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x80) = 0xffff57ff;
    do {
      psVar8 = (short *)(**(int **)(caller_r14 + -0x88) + iVar5);
      sVar1 = *psVar8;
      pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x58);
      *(code **)(caller_r14 + -0x60) = pcVar2;
      uVar6 = (*pcVar2)((int)sVar1,psVar8 + 2);
      if (uVar6 != 0) {
        psVar8 = (short *)(**(int **)(caller_r14 + -0x88) + iVar5);
        *(short **)(caller_r14 + -0x70) = psVar8;
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar6 & *(uint *)(caller_r14 + -0x80),(int)*psVar8);
      }
      iVar5 = iVar5 + 0x10;
      *(int *)(caller_r14 + -0x6c) = iVar5;
      iVar9 = iVar9 + 1;
    } while (iVar9 < **(short **)(caller_r14 + -0x68));
  }
  _DAT_6a000030 = 0x6a000000;
  iVar9 = 1;
  iVar5 = 0;
  do {
    *(int *)(iVar5 + 0x6a000000) = iVar5 + 0x6a000000;
    *(int *)(iVar5 + 0x6a000008) = iVar5 + 0x6a000008;
    *(int *)(iVar5 + 0x6a000010) = iVar5 + 0x6a000010;
    iVar9 = iVar9 + -1;
    iVar5 = iVar5 + 0x18;
  } while (-1 < iVar9);
  iVar5 = 0;
  iVar9 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar9;
  if (0 < iVar9) {
    iVar9 = 0;
    do {
      puVar4 = (char*)PTR_DAT_10011cbc + iVar9;
      *(void **)(caller_r14 + -0x80) = puVar4;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar7 = *(uint32_t *)((char*)puVar4 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar2 = *(code **)((char*)puVar4 + 8);
      iVar9 = iVar9 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar2;
      (*pcVar2)(uVar7);
      iVar5 = iVar5 + 1;
    } while (iVar5 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
