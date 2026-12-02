/* @k10d dispatch_timeout_event @ 0x1000fc22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dispatch_timeout_event(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint32_t uVar4;
  code *pcVar5;
  int iVar6;
  int *caller_r11;
  int *r12_in;
  int caller_r14;
  
  while( true ) {
    piVar2 = (int *)*r12_in;
    if (piVar2 == r12_in) {
      return 0;
    }
    iVar6 = (int)*(short *)(piVar2 + 3);
    if (piVar2[2] != 0) break;
    if ((*(ushort *)((int)piVar2 + 0xe) & 8) == 0) {
      iVar3 = iVar6 * 0x1c;
      insert_into_timeout_queue_10011644(*caller_r11 + iVar3 + *(int *)(caller_r14 + -4));
      *(uint32_t *)(*caller_r11 + iVar3 + -0x14) = *(uint32_t *)(*caller_r11 + iVar3 + -0xc);
      insert_into_timeout_queue_1000fcd4((uint32_t *)(*caller_r11 + iVar3 + *(int *)(caller_r14 + -4)));
      iVar3 = *caller_r11 + iVar3;
      if ((*(ushort *)(iVar3 + -0xe) & 2) == 0) {
        r12_in = *(int **)(caller_r14 + -0xc);
      }
      else {
        pcVar5 = *(code **)(iVar3 + -8);
        uVar4 = *(uint32_t *)(iVar3 + -4);
        (*(code *)0x105370b0/*ROM*/)(iVar6);
        (*pcVar5)(uVar4);
        (*(code *)0x105370be/*ROM*/)(iVar6);
        r12_in = *(int **)(caller_r14 + -0xc);
      }
    }
    else {
      iVar3 = iVar6 * 0x18;
      insert_into_timeout_queue_10011644(**(int **)(caller_r14 + -0x10) + iVar3 + *(int *)(caller_r14 + -8));
      iVar1 = **(int **)(caller_r14 + -0x10) + iVar3;
      *(int *)(iVar1 + -0x18) = iVar1 + *(int *)(caller_r14 + -8);
      iVar3 = iVar3 + **(int **)(caller_r14 + -0x10);
      pcVar5 = *(code **)(iVar3 + -8);
      uVar4 = *(uint32_t *)(iVar3 + -4);
      lens_fw_update_stub_105370cc(iVar6);
      (*pcVar5)(uVar4);
      lens_fw_update_stub_105370da(iVar6);
      r12_in = *(int **)(caller_r14 + -0xc);
    }
  }
  piVar2[2] = piVar2[2] + -1;
  return 0;
}
