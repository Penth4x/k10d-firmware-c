/* @k10d initialize_kernel_dispatch_tables @ 0x1000ed18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_kernel_dispatch_tables(void)

{
  short sVar1;
  code *pcVar2;
  int iVar3;
  void *puVar4;
  uint uVar5;
  uint32_t uVar6;
  short *psVar7;
  int caller_r8;
  int iVar8;
  int caller_r9;
  int iVar9;
  uint32_t *caller_r10;
  uint16_t *puVar10;
  uint32_t *puVar11;
  int caller_r14;
  
  while( true ) {
    caller_r8 = caller_r8 + 1;
    caller_r9 = caller_r9 + 0x1c;
    if (**(short **)(caller_r14 + -0x48) < caller_r8) break;
    psVar7 = (short *)(*(int *)(caller_r14 + -0x28) + caller_r9);
    uVar5 = (*(code *)*caller_r10)((int)*psVar7,psVar7 + 2);
    if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
      iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x24),(int)*psVar7);
    }
  }
  iVar8 = 0;
  if (0 < DAT_10011d30/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -0x3c) = &DAT_10011cb0/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x20) = 0xffffe5ff;
    do {
      uVar5 = (*(code *)**(uint32_t **)(caller_r14 + -0x3c))
                        ((int)*(short *)((char*)SUB_10011ce8 + iVar9),(short *)((char*)SUB_10011ce8 + iVar9) + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x20),(int)*(short *)((char*)SUB_10011ce8 + iVar9));
      }
      iVar8 = iVar8 + 1;
      iVar9 = iVar9 + 0xc;
    } while (iVar8 < DAT_10011d30/*ROM*/);
  }
  iVar8 = 0;
  if (0 < DAT_10011d48/*ROM*/) {
    iVar9 = 0;
    do {
      iVar8 = iVar8 + 1;
      *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar9) = 0xfffe;
      iVar9 = iVar9 + 10;
    } while (iVar8 < DAT_10011d48/*ROM*/);
  }
  iVar8 = 0;
  if (0 < DAT_10011d2e/*ROM*/) {
    *(uint32_t *)(caller_r14 + -0x78) = 0;
    *(uint32_t *)(caller_r14 + -0x1c) = 0xffffdfff;
    do {
      psVar7 = (short *)(DAT_10011ce4/*ROM*/ + *(int *)(caller_r14 + -0x78));
      uVar5 = (*DAT_10011cac/*ROM*/)((int)*psVar7,psVar7 + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x1c),
                     (int)*(short *)(DAT_10011ce4/*ROM*/ + *(int *)(caller_r14 + -0x78)));
      }
      *(int *)(caller_r14 + -0x78) = *(int *)(caller_r14 + -0x78) + 0x10;
      iVar8 = iVar8 + 1;
    } while (iVar8 < DAT_10011d2e/*ROM*/);
  }
  iVar8 = 0;
  if (0 < DAT_10011d46/*ROM*/) {
    iVar9 = 0;
    do {
      iVar8 = iVar8 + 1;
      *(uint16_t *)(DAT_10011d10/*ROM*/ + iVar9) = 0xfffe;
      iVar9 = iVar9 + 0xc;
    } while (iVar8 < DAT_10011d46/*ROM*/);
  }
  iVar8 = 0;
  if (0 < DAT_10011d2c/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -0x38) = &DAT_10011ca8/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x18) = 0xffffd7ff;
    do {
      uVar5 = (*(code *)**(uint32_t **)(caller_r14 + -0x38))
                        ((int)*(short *)(DAT_10011ce0/*ROM*/ + iVar9),(short *)(DAT_10011ce0/*ROM*/ + iVar9) + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x18),(int)*(short *)(DAT_10011ce0/*ROM*/ + iVar9));
      }
      iVar8 = iVar8 + 1;
      iVar9 = iVar9 + 0xc;
    } while (iVar8 < DAT_10011d2c/*ROM*/);
  }
  iVar8 = 0;
  if (0 < DAT_10011d44/*ROM*/) {
    iVar9 = 0;
    do {
      *(uint16_t *)(DAT_10011d0c/*ROM*/ + iVar9) = 0xfffe;
      iVar8 = iVar8 + 1;
      iVar9 = iVar9 + 0x1c;
    } while (iVar8 < DAT_10011d44/*ROM*/);
  }
  *(short **)(caller_r14 + -0x6c) = &DAT_10011d2a/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d2a/*ROM*/) {
    iVar9 = 0;
    *(uint32_t *)(caller_r14 + -0x14) = 0xffffcfff;
    do {
      uVar5 = (*DAT_10011ca4/*ROM*/)((int)*(short *)(DAT_10011cdc/*ROM*/ + iVar9),
                              (short *)(DAT_10011cdc/*ROM*/ + iVar9) + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x14),(int)*(short *)(DAT_10011cdc/*ROM*/ + iVar9));
      }
      iVar8 = iVar8 + 1;
      iVar9 = iVar9 + 0x10;
    } while (iVar8 < **(short **)(caller_r14 + -0x6c));
  }
  iVar8 = 0;
  if (0 < DAT_10011d42/*ROM*/) {
    iVar9 = 0;
    do {
      *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar9) = 0xfffe;
      iVar8 = iVar8 + 1;
      iVar9 = iVar9 + 0x10;
    } while (iVar8 < DAT_10011d42/*ROM*/);
  }
  *(short **)(caller_r14 + -0x70) = &DAT_10011d28/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d28/*ROM*/) {
    iVar9 = 0;
    *(uint32_t *)(caller_r14 + -0x10) = 0xffffc3ff;
    do {
      uVar5 = (*DAT_10011ca0/*ROM*/)((int)*(short *)(DAT_10011cd8/*ROM*/ + iVar9),
                              (short *)(DAT_10011cd8/*ROM*/ + iVar9) + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x10),(int)*(short *)(DAT_10011cd8/*ROM*/ + iVar9));
      }
      iVar9 = iVar9 + 0xc;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x70));
  }
  iVar8 = 0;
  if (0 < DAT_10011d40/*ROM*/) {
    iVar9 = 0;
    do {
      iVar8 = iVar8 + 1;
      *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar9) = 0xfffe;
      iVar9 = iVar9 + 0xe;
    } while (iVar8 < DAT_10011d40/*ROM*/);
  }
  *(short **)(caller_r14 + -0x60) = &DAT_10011d26/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d26/*ROM*/) {
    iVar9 = 0;
    *(uint32_t *)(caller_r14 + -0xc) = 0xffff7fff;
    do {
      uVar5 = (*DAT_10011c9c/*ROM*/)((int)*(short *)(DAT_10011cd4/*ROM*/ + iVar9),
                              (short *)(DAT_10011cd4/*ROM*/ + iVar9) + 1);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0xc),(int)*(short *)(DAT_10011cd4/*ROM*/ + iVar9));
      }
      iVar9 = iVar9 + 6;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x60));
  }
  iVar8 = 0;
  if (0 < DAT_10011d3e/*ROM*/) {
    iVar9 = 0;
    do {
      *(uint16_t *)(DAT_10011d00/*ROM*/ + iVar9) = 0xfffe;
      iVar8 = iVar8 + 1;
      iVar9 = iVar9 + 0x24;
    } while (iVar8 < DAT_10011d3e/*ROM*/);
  }
  iVar8 = 0;
  if (0 < DAT_10011d24/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -0x7c) = &DAT_10011cd0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x34) = &DAT_10011c98/*ROM*/;
    *(uint32_t *)(caller_r14 + -8) = 0xffff77ff;
    do {
      psVar7 = (short *)(**(int **)(caller_r14 + -0x7c) + iVar9);
      uVar5 = (*(code *)**(uint32_t **)(caller_r14 + -0x34))((int)*psVar7,psVar7 + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -8),
                     (int)*(short *)(**(int **)(caller_r14 + -0x7c) + iVar9));
      }
      iVar9 = iVar9 + 0x14;
      iVar3 = (int)DAT_10011d24/*ROM*/;
      iVar8 = iVar8 + 1;
      *(int *)(caller_r14 + -0x84) = iVar3;
    } while (iVar8 < iVar3);
  }
  iVar8 = 0;
  if (0 < DAT_10011d3c/*ROM*/) {
    iVar9 = 0;
    do {
      puVar10 = (uint16_t *)(DAT_10011cfc/*ROM*/ + iVar9);
      iVar9 = iVar9 + 0x18;
      *puVar10 = 0xfffe;
      iVar8 = iVar8 + 1;
    } while (iVar8 < DAT_10011d3c/*ROM*/);
  }
  *(short **)(caller_r14 + -0x74) = &DAT_10011d22/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d22/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -100) = &DAT_10011ccc/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x30) = &LAB_10011c94;
    *(uint32_t *)(caller_r14 + -4) = 0xffffbbff;
    do {
      psVar7 = (short *)(**(int **)(caller_r14 + -100) + iVar9);
      sVar1 = *psVar7;
      pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x30);
      *(code **)(caller_r14 + -0x78) = pcVar2;
      uVar5 = (*pcVar2)((int)sVar1,psVar7 + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -4),
                     (int)*(short *)(**(int **)(caller_r14 + -100) + iVar9));
      }
      iVar9 = iVar9 + 0x14;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x74));
  }
  iVar8 = 0;
  if (0 < DAT_10011d3a/*ROM*/) {
    iVar9 = 0;
    do {
      iVar8 = iVar8 + 1;
      *(uint16_t *)(DAT_10011cf8/*ROM*/ + iVar9) = 0xfffe;
      iVar9 = iVar9 + 0x20;
    } while (iVar8 < DAT_10011d3a/*ROM*/);
  }
  *(short **)(caller_r14 + -0x5c) = &DAT_10011d20/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d20/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -0x2c) = &DAT_10011c90/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x40) = 0xffff5fff;
    do {
      uVar5 = (*(code *)**(uint32_t **)(caller_r14 + -0x2c))
                        ((int)*(short *)(DAT_10011cc8/*ROM*/ + iVar9),(short *)(DAT_10011cc8/*ROM*/ + iVar9) + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x40),(int)*(short *)(DAT_10011cc8/*ROM*/ + iVar9));
      }
      iVar9 = iVar9 + 0x14;
      sVar1 = **(short **)(caller_r14 + -0x5c);
      iVar8 = iVar8 + 1;
      *(int *)(caller_r14 + -0x88) = (int)sVar1;
    } while (iVar8 < sVar1);
  }
  iVar9 = 0;
  iVar8 = (int)DAT_10011d38/*ROM*/;
  *(int *)(caller_r14 + -0x4c) = iVar8;
  if (0 < iVar8) {
    iVar8 = 0;
    do {
      puVar11 = (uint32_t *)(DAT_10011cf4/*ROM*/ + iVar8);
      *(uint32_t *)(caller_r14 + -100) = 0;
      *puVar11 = 0;
      iVar8 = iVar8 + 0x1c;
      *(int *)(caller_r14 + -0x7c) = iVar8;
      iVar9 = iVar9 + 1;
    } while (iVar9 < DAT_10011d38/*ROM*/);
  }
  *(short **)(caller_r14 + -0x44) = &DAT_10011d1e/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d1e/*ROM*/) {
    *(uint32_t *)(caller_r14 + -0x84) = 0;
    *(uint32_t **)(caller_r14 + -0x4c) = &DAT_10011cc4/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x54) = &DAT_10011c8c/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x50) = 0xffffb1ff;
    do {
      psVar7 = (short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84));
      uVar5 = (*(code *)**(uint32_t **)(caller_r14 + -0x54))((int)*psVar7,psVar7 + 2);
      if (uVar5 != 0) {
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x50),
                     (int)*(short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84)));
      }
      iVar9 = *(int *)(caller_r14 + -0x84) + 0x18;
      *(int *)(caller_r14 + -0x68) = iVar9;
      *(int *)(caller_r14 + -0x84) = iVar9;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x44));
  }
  iVar9 = 0;
  iVar8 = (int)DAT_10011d36/*ROM*/;
  *(int *)(caller_r14 + -0x44) = iVar8;
  if (0 < iVar8) {
    iVar8 = 0;
    do {
      puVar11 = (uint32_t *)(DAT_10011cf0/*ROM*/ + iVar8);
      *(uint32_t *)(caller_r14 + -0x5c) = 0;
      *puVar11 = 0;
      iVar8 = iVar8 + 0x18;
      iVar9 = iVar9 + 1;
      iVar3 = (int)DAT_10011d36/*ROM*/;
      *(int *)(caller_r14 + -0x74) = iVar3;
    } while (iVar9 < iVar3);
  }
  *(short **)(caller_r14 + -0x68) = &DAT_10011d1c/*ROM*/;
  iVar8 = 0;
  if (0 < DAT_10011d1c/*ROM*/) {
    iVar9 = 0;
    *(uint32_t **)(caller_r14 + -0x88) = &DAT_10011cc0/*ROM*/;
    *(uint32_t **)(caller_r14 + -0x58) = &DAT_10011c88/*ROM*/;
    *(uint32_t *)(caller_r14 + -0x80) = 0xffff57ff;
    do {
      psVar7 = (short *)(**(int **)(caller_r14 + -0x88) + iVar9);
      sVar1 = *psVar7;
      pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x58);
      *(code **)(caller_r14 + -0x60) = pcVar2;
      uVar5 = (*pcVar2)((int)sVar1,psVar7 + 2);
      if (uVar5 != 0) {
        psVar7 = (short *)(**(int **)(caller_r14 + -0x88) + iVar9);
        *(short **)(caller_r14 + -0x70) = psVar7;
                    /* WARNING: Subroutine does not return */
        iterate_virtual_callback_table(uVar5 & *(uint *)(caller_r14 + -0x80),(int)*psVar7);
      }
      iVar9 = iVar9 + 0x10;
      *(int *)(caller_r14 + -0x6c) = iVar9;
      iVar8 = iVar8 + 1;
    } while (iVar8 < **(short **)(caller_r14 + -0x68));
  }
  _DAT_6a000030 = 0x6a000000;
  iVar8 = 1;
  iVar9 = 0;
  do {
    *(int *)(iVar9 + 0x6a000000) = iVar9 + 0x6a000000;
    *(int *)(iVar9 + 0x6a000008) = iVar9 + 0x6a000008;
    *(int *)(iVar9 + 0x6a000010) = iVar9 + 0x6a000010;
    iVar8 = iVar8 + -1;
    iVar9 = iVar9 + 0x18;
  } while (-1 < iVar8);
  iVar9 = 0;
  iVar8 = (int)DAT_10011d1a/*ROM*/;
  *(int *)(caller_r14 + -0x48) = iVar8;
  if (0 < iVar8) {
    iVar8 = 0;
    do {
      puVar4 = (char*)PTR_DAT_10011cbc + iVar8;
      *(void **)(caller_r14 + -0x80) = puVar4;
      *(uint32_t *)(caller_r14 + -0x58) = 4;
      uVar6 = *(uint32_t *)((char*)puVar4 + 4);
      *(uint32_t *)(caller_r14 + -0x50) = 8;
      pcVar2 = *(code **)((char*)puVar4 + 8);
      iVar8 = iVar8 + 0xc;
      *(code **)(caller_r14 + -0x54) = pcVar2;
      (*pcVar2)(uVar6);
      iVar9 = iVar9 + 1;
    } while (iVar9 < DAT_10011d1a/*ROM*/);
  }
  svc_raise_dicr_thunk();
  return;
}
