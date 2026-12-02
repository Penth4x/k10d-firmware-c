/* @k10d initialize_kernel_task_tables_1000ea28 @ 0x1000ea28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_kernel_task_tables_1000ea28(void)

{
  short sVar1;
  code *pcVar2;
  uint uVar3;
  int iVar4;
  uint16_t *puVar5;
  void *puVar6;
  int iVar7;
  uint uVar8;
  uint32_t uVar9;
  int iVar10;
  uint32_t *puVar11;
  short *psVar12;
  int caller_r14;
  
  uVar8 = DAT_10011c38/*ROM*/;
  if (DAT_10011d4a/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(2,(int)DAT_10011d4a/*ROM*/);
  }
  if (DAT_10011d48/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(4,(int)DAT_10011d48/*ROM*/);
  }
  if (DAT_10011d46/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(8,(int)DAT_10011d46/*ROM*/);
  }
  if (DAT_10011d44/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(0x10,(int)DAT_10011d44/*ROM*/);
  }
  if (DAT_10011d42/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(0x20,(int)DAT_10011d42/*ROM*/);
  }
  if (DAT_10011d40/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(0x40,(int)DAT_10011d40/*ROM*/);
  }
  if (DAT_10011d3e/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
    kernel_panic(0x80,(int)DAT_10011d3e/*ROM*/);
  }
  if (-1 < DAT_10011d3c/*ROM*/) {
    if (DAT_10011d3a/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
      kernel_panic(0x200,(int)DAT_10011d3a/*ROM*/);
    }
    if (DAT_10011d38/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
      kernel_panic(0x400,(int)DAT_10011d38/*ROM*/);
    }
    if (DAT_10011d36/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
      kernel_panic(0x800,(int)DAT_10011d36/*ROM*/);
    }
    if (0x5f < DAT_10011c38/*ROM*/) {
      uVar3 = DAT_10011c38/*ROM*/ & 3;
      *(uint *)(caller_r14 + -0x40) = uVar3;
      if (uVar3 != 0) {
                    /* WARNING: Subroutine does not return */
        kernel_panic(0x1000,uVar8);
      }
      if (-1 < DAT_10011d1a/*ROM*/) {
        if (DAT_10011d18/*ROM*/ < 0) {
                    /* WARNING: Subroutine does not return */
          kernel_panic(0x4000,(int)DAT_10011d18/*ROM*/);
        }
        kernel_sched_setup();
        _DAT_6a003754 = 0;
        iVar7 = (int)DAT_10011d4c/*ROM*/;
        iVar4 = ((int)(((uint)(iVar7 >> 4) >> 0x1b) + iVar7) >> 5) + (uint)(iVar7 < 0x400);
        if (0 < iVar4) {
          iVar4 = iVar4 + -3;
          iVar10 = 0;
          if (2 < iVar4) {
            do {
              *(uint32_t *)(iVar10 + 0x6a003750) = 0;
              *(uint32_t *)(&DAT_6a003754 + iVar10) = 0;
              *(uint32_t *)(&DAT_6a003758 + iVar10) = 0;
              iVar4 = iVar4 + -3;
              iVar10 = iVar10 + 0xc;
            } while (-1 < iVar4);
          }
          for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
            *(uint32_t *)(iVar10 + 0x6a003750) = 0;
            iVar10 = iVar10 + 4;
          }
        }
        iVar7 = iVar7 + (uint)(iVar7 < 0x400);
        if (-1 < iVar7 + -1) {
          iVar7 = iVar7 + -3;
          iVar4 = 0;
          if (2 < iVar7) {
            do {
              *(uint16_t *)(iVar4 + 0x6a0036d2) = 0xffff;
              *(uint16_t *)(iVar4 + 0x6a0036d0) = 0xffff;
              *(uint16_t *)(iVar4 + 0x6a0036d6) = 0xffff;
              *(uint16_t *)(iVar4 + 0x6a0036d4) = 0xffff;
              *(uint16_t *)(iVar4 + 0x6a0036da) = 0xffff;
              *(uint16_t *)(iVar4 + 0x6a0036d8) = 0xffff;
              iVar7 = iVar7 + -3;
              iVar4 = iVar4 + 0xc;
            } while (-1 < iVar7);
          }
          for (iVar7 = iVar7 + 2; -1 < iVar7; iVar7 = iVar7 + -1) {
            *(uint16_t *)(iVar4 + 0x6a0036d2) = 0xffff;
            *(uint16_t *)(iVar4 + 0x6a0036d0) = 0xffff;
            iVar4 = iVar4 + 4;
          }
        }
        zero_two_word_struct((uint32_t *)0x6a0036c8);
        _DAT_6a0036c6 = 0xffff;
        _DAT_6a0036c4 = 0xffff;
        _DAT_6a0036c0 = &DAT_6a0036bc;
        _DAT_6a0036bc = &DAT_6a0036bc;
        init_kernel_timer_struct();
        if (0 < DAT_10011d4a/*ROM*/) {
          iVar7 = 0x44;
          iVar4 = (int)DAT_10011d4a/*ROM*/;
          do {
            puVar5 = (uint16_t *)(iVar7 + 0x6a001be8);
            iVar7 = iVar7 + 0x44;
            *puVar5 = 0xfffe;
          } while (iVar7 <= iVar4 * 0x44);
        }
        *(short **)(caller_r14 + -0x48) = &DAT_10011d32/*ROM*/;
        iVar4 = 1;
        if (0 < DAT_10011d32/*ROM*/) {
          iVar7 = 0x1c;
          *(void **)(caller_r14 + -0x28) = &DAT_10011c24/*ROM*/;
          *(uint32_t *)(caller_r14 + -0x24) = 0xfffffbff;
          do {
            psVar12 = (short *)(*(int *)(caller_r14 + -0x28) + iVar7);
            uVar8 = (*(code *)PTR_FUN_10011cb4)((int)*psVar12,psVar12 + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x24),(int)*psVar12);
            }
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0x1c;
          } while (iVar4 <= **(short **)(caller_r14 + -0x48));
        }
        iVar4 = 0;
        if (0 < DAT_10011d30/*ROM*/) {
          iVar7 = 0;
          *(uint32_t **)(caller_r14 + -0x3c) = &DAT_10011cb0/*ROM*/;
          *(uint32_t *)(caller_r14 + -0x20) = 0xffffe5ff;
          do {
            uVar8 = (*(code *)**(uint32_t **)(caller_r14 + -0x3c))
                              ((int)*(short *)((char*)SUB_10011ce8 + iVar7),
                               (short *)((char*)SUB_10011ce8 + iVar7) + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x20),
                           (int)*(short *)((char*)SUB_10011ce8 + iVar7));
            }
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0xc;
          } while (iVar4 < DAT_10011d30/*ROM*/);
        }
        iVar4 = 0;
        if (0 < DAT_10011d48/*ROM*/) {
          iVar7 = 0;
          do {
            iVar4 = iVar4 + 1;
            *(uint16_t *)(DAT_10011d14/*ROM*/ + iVar7) = 0xfffe;
            iVar7 = iVar7 + 10;
          } while (iVar4 < DAT_10011d48/*ROM*/);
        }
        iVar4 = 0;
        if (0 < DAT_10011d2e/*ROM*/) {
          *(uint32_t *)(caller_r14 + -0x78) = 0;
          *(uint32_t *)(caller_r14 + -0x1c) = 0xffffdfff;
          do {
            psVar12 = (short *)(DAT_10011ce4/*ROM*/ + *(int *)(caller_r14 + -0x78));
            uVar8 = (*DAT_10011cac/*ROM*/)((int)*psVar12,psVar12 + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x1c),
                           (int)*(short *)(DAT_10011ce4/*ROM*/ + *(int *)(caller_r14 + -0x78)));
            }
            *(int *)(caller_r14 + -0x78) = *(int *)(caller_r14 + -0x78) + 0x10;
            iVar4 = iVar4 + 1;
          } while (iVar4 < DAT_10011d2e/*ROM*/);
        }
        iVar4 = 0;
        if (0 < DAT_10011d46/*ROM*/) {
          iVar7 = 0;
          do {
            iVar4 = iVar4 + 1;
            *(uint16_t *)(DAT_10011d10/*ROM*/ + iVar7) = 0xfffe;
            iVar7 = iVar7 + 0xc;
          } while (iVar4 < DAT_10011d46/*ROM*/);
        }
        iVar4 = 0;
        if (0 < DAT_10011d2c/*ROM*/) {
          iVar7 = 0;
          *(uint32_t **)(caller_r14 + -0x38) = &DAT_10011ca8/*ROM*/;
          *(uint32_t *)(caller_r14 + -0x18) = 0xffffd7ff;
          do {
            uVar8 = (*(code *)**(uint32_t **)(caller_r14 + -0x38))
                              ((int)*(short *)(DAT_10011ce0/*ROM*/ + iVar7),
                               (short *)(DAT_10011ce0/*ROM*/ + iVar7) + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x18),
                           (int)*(short *)(DAT_10011ce0/*ROM*/ + iVar7));
            }
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0xc;
          } while (iVar4 < DAT_10011d2c/*ROM*/);
        }
        iVar4 = 0;
        if (0 < DAT_10011d44/*ROM*/) {
          iVar7 = 0;
          do {
            *(uint16_t *)(DAT_10011d0c/*ROM*/ + iVar7) = 0xfffe;
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0x1c;
          } while (iVar4 < DAT_10011d44/*ROM*/);
        }
        *(short **)(caller_r14 + -0x6c) = &DAT_10011d2a/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d2a/*ROM*/) {
          iVar7 = 0;
          *(uint32_t *)(caller_r14 + -0x14) = 0xffffcfff;
          do {
            uVar8 = (*DAT_10011ca4/*ROM*/)((int)*(short *)(DAT_10011cdc/*ROM*/ + iVar7),
                                    (short *)(DAT_10011cdc/*ROM*/ + iVar7) + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x14),
                           (int)*(short *)(DAT_10011cdc/*ROM*/ + iVar7));
            }
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0x10;
          } while (iVar4 < **(short **)(caller_r14 + -0x6c));
        }
        iVar4 = 0;
        if (0 < DAT_10011d42/*ROM*/) {
          iVar7 = 0;
          do {
            *(uint16_t *)(DAT_10011d08/*ROM*/ + iVar7) = 0xfffe;
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0x10;
          } while (iVar4 < DAT_10011d42/*ROM*/);
        }
        *(short **)(caller_r14 + -0x70) = &DAT_10011d28/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d28/*ROM*/) {
          iVar7 = 0;
          *(uint32_t *)(caller_r14 + -0x10) = 0xffffc3ff;
          do {
            uVar8 = (*DAT_10011ca0/*ROM*/)((int)*(short *)(DAT_10011cd8/*ROM*/ + iVar7),
                                    (short *)(DAT_10011cd8/*ROM*/ + iVar7) + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x10),
                           (int)*(short *)(DAT_10011cd8/*ROM*/ + iVar7));
            }
            iVar7 = iVar7 + 0xc;
            iVar4 = iVar4 + 1;
          } while (iVar4 < **(short **)(caller_r14 + -0x70));
        }
        iVar4 = 0;
        if (0 < DAT_10011d40/*ROM*/) {
          iVar7 = 0;
          do {
            iVar4 = iVar4 + 1;
            *(uint16_t *)(DAT_10011d04/*ROM*/ + iVar7) = 0xfffe;
            iVar7 = iVar7 + 0xe;
          } while (iVar4 < DAT_10011d40/*ROM*/);
        }
        *(short **)(caller_r14 + -0x60) = &DAT_10011d26/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d26/*ROM*/) {
          iVar7 = 0;
          *(uint32_t *)(caller_r14 + -0xc) = 0xffff7fff;
          do {
            uVar8 = (*DAT_10011c9c/*ROM*/)((int)*(short *)(DAT_10011cd4/*ROM*/ + iVar7),
                                    (short *)(DAT_10011cd4/*ROM*/ + iVar7) + 1);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0xc),(int)*(short *)(DAT_10011cd4/*ROM*/ + iVar7)
                          );
            }
            iVar7 = iVar7 + 6;
            iVar4 = iVar4 + 1;
          } while (iVar4 < **(short **)(caller_r14 + -0x60));
        }
        iVar4 = 0;
        if (0 < DAT_10011d3e/*ROM*/) {
          iVar7 = 0;
          do {
            *(uint16_t *)(DAT_10011d00/*ROM*/ + iVar7) = 0xfffe;
            iVar4 = iVar4 + 1;
            iVar7 = iVar7 + 0x24;
          } while (iVar4 < DAT_10011d3e/*ROM*/);
        }
        iVar4 = 0;
        if (0 < DAT_10011d24/*ROM*/) {
          iVar7 = 0;
          *(uint32_t **)(caller_r14 + -0x7c) = &DAT_10011cd0/*ROM*/;
          *(uint32_t **)(caller_r14 + -0x34) = &DAT_10011c98/*ROM*/;
          *(uint32_t *)(caller_r14 + -8) = 0xffff77ff;
          do {
            psVar12 = (short *)(**(int **)(caller_r14 + -0x7c) + iVar7);
            uVar8 = (*(code *)**(uint32_t **)(caller_r14 + -0x34))((int)*psVar12,psVar12 + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -8),
                           (int)*(short *)(**(int **)(caller_r14 + -0x7c) + iVar7));
            }
            iVar7 = iVar7 + 0x14;
            iVar10 = (int)DAT_10011d24/*ROM*/;
            iVar4 = iVar4 + 1;
            *(int *)(caller_r14 + -0x84) = iVar10;
          } while (iVar4 < iVar10);
        }
        iVar4 = 0;
        if (0 < DAT_10011d3c/*ROM*/) {
          iVar7 = 0;
          do {
            puVar5 = (uint16_t *)(DAT_10011cfc/*ROM*/ + iVar7);
            iVar7 = iVar7 + 0x18;
            *puVar5 = 0xfffe;
            iVar4 = iVar4 + 1;
          } while (iVar4 < DAT_10011d3c/*ROM*/);
        }
        *(short **)(caller_r14 + -0x74) = &DAT_10011d22/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d22/*ROM*/) {
          iVar7 = 0;
          *(uint32_t **)(caller_r14 + -100) = &DAT_10011ccc/*ROM*/;
          *(uint32_t **)(caller_r14 + -0x30) = &LAB_10011c94;
          *(uint32_t *)(caller_r14 + -4) = 0xffffbbff;
          do {
            psVar12 = (short *)(**(int **)(caller_r14 + -100) + iVar7);
            sVar1 = *psVar12;
            pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x30);
            *(code **)(caller_r14 + -0x78) = pcVar2;
            uVar8 = (*pcVar2)((int)sVar1,psVar12 + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -4),
                           (int)*(short *)(**(int **)(caller_r14 + -100) + iVar7));
            }
            iVar7 = iVar7 + 0x14;
            iVar4 = iVar4 + 1;
          } while (iVar4 < **(short **)(caller_r14 + -0x74));
        }
        iVar4 = 0;
        if (0 < DAT_10011d3a/*ROM*/) {
          iVar7 = 0;
          do {
            iVar4 = iVar4 + 1;
            *(uint16_t *)(DAT_10011cf8/*ROM*/ + iVar7) = 0xfffe;
            iVar7 = iVar7 + 0x20;
          } while (iVar4 < DAT_10011d3a/*ROM*/);
        }
        *(short **)(caller_r14 + -0x5c) = &DAT_10011d20/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d20/*ROM*/) {
          iVar7 = 0;
          *(uint32_t **)(caller_r14 + -0x2c) = &DAT_10011c90/*ROM*/;
          *(uint32_t *)(caller_r14 + -0x40) = 0xffff5fff;
          do {
            uVar8 = (*(code *)**(uint32_t **)(caller_r14 + -0x2c))
                              ((int)*(short *)(DAT_10011cc8/*ROM*/ + iVar7),
                               (short *)(DAT_10011cc8/*ROM*/ + iVar7) + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x40),
                           (int)*(short *)(DAT_10011cc8/*ROM*/ + iVar7));
            }
            iVar7 = iVar7 + 0x14;
            sVar1 = **(short **)(caller_r14 + -0x5c);
            iVar4 = iVar4 + 1;
            *(int *)(caller_r14 + -0x88) = (int)sVar1;
          } while (iVar4 < sVar1);
        }
        iVar7 = 0;
        iVar4 = (int)DAT_10011d38/*ROM*/;
        *(int *)(caller_r14 + -0x4c) = iVar4;
        if (0 < iVar4) {
          iVar4 = 0;
          do {
            puVar11 = (uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4);
            *(uint32_t *)(caller_r14 + -100) = 0;
            *puVar11 = 0;
            iVar4 = iVar4 + 0x1c;
            *(int *)(caller_r14 + -0x7c) = iVar4;
            iVar7 = iVar7 + 1;
          } while (iVar7 < DAT_10011d38/*ROM*/);
        }
        *(short **)(caller_r14 + -0x44) = &DAT_10011d1e/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d1e/*ROM*/) {
          *(uint32_t *)(caller_r14 + -0x84) = 0;
          *(uint32_t **)(caller_r14 + -0x4c) = &DAT_10011cc4/*ROM*/;
          *(uint32_t **)(caller_r14 + -0x54) = &DAT_10011c8c/*ROM*/;
          *(uint32_t *)(caller_r14 + -0x50) = 0xffffb1ff;
          do {
            psVar12 = (short *)(**(int **)(caller_r14 + -0x4c) + *(int *)(caller_r14 + -0x84));
            uVar8 = (*(code *)**(uint32_t **)(caller_r14 + -0x54))((int)*psVar12,psVar12 + 2);
            if (uVar8 != 0) {
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x50),
                           (int)*(short *)(**(int **)(caller_r14 + -0x4c) +
                                          *(int *)(caller_r14 + -0x84)));
            }
            iVar7 = *(int *)(caller_r14 + -0x84) + 0x18;
            *(int *)(caller_r14 + -0x68) = iVar7;
            *(int *)(caller_r14 + -0x84) = iVar7;
            iVar4 = iVar4 + 1;
          } while (iVar4 < **(short **)(caller_r14 + -0x44));
        }
        iVar7 = 0;
        iVar4 = (int)DAT_10011d36/*ROM*/;
        *(int *)(caller_r14 + -0x44) = iVar4;
        if (0 < iVar4) {
          iVar4 = 0;
          do {
            puVar11 = (uint32_t *)(DAT_10011cf0/*ROM*/ + iVar4);
            *(uint32_t *)(caller_r14 + -0x5c) = 0;
            *puVar11 = 0;
            iVar4 = iVar4 + 0x18;
            iVar7 = iVar7 + 1;
            iVar10 = (int)DAT_10011d36/*ROM*/;
            *(int *)(caller_r14 + -0x74) = iVar10;
          } while (iVar7 < iVar10);
        }
        *(short **)(caller_r14 + -0x68) = &DAT_10011d1c/*ROM*/;
        iVar4 = 0;
        if (0 < DAT_10011d1c/*ROM*/) {
          iVar7 = 0;
          *(uint32_t **)(caller_r14 + -0x88) = &DAT_10011cc0/*ROM*/;
          *(uint32_t **)(caller_r14 + -0x58) = &DAT_10011c88/*ROM*/;
          *(uint32_t *)(caller_r14 + -0x80) = 0xffff57ff;
          do {
            psVar12 = (short *)(**(int **)(caller_r14 + -0x88) + iVar7);
            sVar1 = *psVar12;
            pcVar2 = (code *)**(uint32_t **)(caller_r14 + -0x58);
            *(code **)(caller_r14 + -0x60) = pcVar2;
            uVar8 = (*pcVar2)((int)sVar1,psVar12 + 2);
            if (uVar8 != 0) {
              psVar12 = (short *)(**(int **)(caller_r14 + -0x88) + iVar7);
              *(short **)(caller_r14 + -0x70) = psVar12;
                    /* WARNING: Subroutine does not return */
              iterate_virtual_callback_table(uVar8 & *(uint *)(caller_r14 + -0x80),(int)*psVar12);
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
            puVar6 = (char*)PTR_DAT_10011cbc + iVar4;
            *(void **)(caller_r14 + -0x80) = puVar6;
            *(uint32_t *)(caller_r14 + -0x58) = 4;
            uVar9 = *(uint32_t *)((char*)puVar6 + 4);
            *(uint32_t *)(caller_r14 + -0x50) = 8;
            pcVar2 = *(code **)((char*)puVar6 + 8);
            iVar4 = iVar4 + 0xc;
            *(code **)(caller_r14 + -0x54) = pcVar2;
            (*pcVar2)(uVar9);
            iVar7 = iVar7 + 1;
          } while (iVar7 < DAT_10011d1a/*ROM*/);
        }
        svc_raise_dicr_thunk();
        return;
      }
                    /* WARNING: Subroutine does not return */
      kernel_panic(0x2000,(int)DAT_10011d1a/*ROM*/);
    }
                    /* WARNING: Subroutine does not return */
    kernel_panic(0x1000,DAT_10011c38/*ROM*/);
  }
                    /* WARNING: Subroutine does not return */
  kernel_panic(0x100,(int)DAT_10011d3c/*ROM*/);
}
