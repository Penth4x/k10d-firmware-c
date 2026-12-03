/* @k10d FUN_1000fb64 @ 0x1000fb64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t FUN_1000fb64(void)

{
  int iVar1;
  int *piVar2;
  int caller_r8;
  uint32_t uVar3;
  code *pcVar4;
  int caller_r10;
  int *caller_r11;
  int *piVar5;
  int caller_r14;
  
  do {
    iVar1 = **(int **)(caller_r14 + -0x10) + caller_r8;
    *(int *)(iVar1 + -0x18) = iVar1 + *(int *)(caller_r14 + -8);
    iVar1 = caller_r8 + **(int **)(caller_r14 + -0x10);
    pcVar4 = *(code **)(iVar1 + -8);
    uVar3 = *(uint32_t *)(iVar1 + -4);
    lens_fw_update_stub_105370cc(caller_r10);
    (*pcVar4)(uVar3);
    lens_fw_update_stub_105370da(caller_r10);
    piVar5 = *(int **)(caller_r14 + -0xc);
    while( true ) {
      piVar2 = (int *)*piVar5;
      if (piVar2 == piVar5) {
        return 0;
      }
      caller_r10 = (int)*(short *)(piVar2 + 3);
      if (piVar2[2] != 0) {
        piVar2[2] = piVar2[2] + -1;
        return 0;
      }
      if ((*(ushort *)((int)piVar2 + 0xe) & 8) != 0) break;
      iVar1 = caller_r10 * 0x1c;
      insert_into_timeout_queue_10011644((int *)(*caller_r11 + iVar1 + *(int *)(caller_r14 + -4)));
      *(uint32_t *)(*caller_r11 + iVar1 + -0x14) = *(uint32_t *)(*caller_r11 + iVar1 + -0xc);
      insert_into_timeout_queue_1000fcd4((uint32_t *)(*caller_r11 + iVar1 + *(int *)(caller_r14 + -4)));
      iVar1 = *caller_r11 + iVar1;
      if ((*(ushort *)(iVar1 + -0xe) & 2) == 0) {
        piVar5 = *(int **)(caller_r14 + -0xc);
      }
      else {
        pcVar4 = *(code **)(iVar1 + -8);
        uVar3 = *(uint32_t *)(iVar1 + -4);
        (*(code *)0x105370b0/*ROM*/)(caller_r10);
        (*pcVar4)(uVar3);
        (*(code *)0x105370be/*ROM*/)(caller_r10);
        piVar5 = *(int **)(caller_r14 + -0xc);
      }
    }
    caller_r8 = caller_r10 * 0x18;
    insert_into_timeout_queue_10011644((int *)(**(int **)(caller_r14 + -0x10) + caller_r8 + *(int *)(caller_r14 + -8)));
  } while( true );
}
