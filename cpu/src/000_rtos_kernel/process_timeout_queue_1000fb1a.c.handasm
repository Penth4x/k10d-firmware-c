/* @k10d process_timeout_queue_1000fb1a @ 0x1000fb1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t process_timeout_queue_1000fb1a(void)

{
  int iVar1;
  int *r1_in;
  int iVar2;
  uint32_t uVar3;
  code *pcVar4;
  int iVar5;
  int *piVar6;
  int caller_r14;
  
  *(uint32_t **)(caller_r14 + -0x10) = &DAT_10011cf0/*ROM*/;
  *(uint32_t *)(caller_r14 + -8) = 0xffffffe8;
  *(uint32_t *)(caller_r14 + -4) = E_ILUSE;
  do {
    iVar5 = (int)*(short *)((int)r1_in + 0xc);
    if (*(int *)((int)r1_in + 8) != 0) {
      *(int *)((int)r1_in + 8) = *(int *)((int)r1_in + 8) + -1;
      return 0;
    }
    if ((*(ushort *)((int)r1_in + 0xe) & 8) == 0) {
      iVar2 = iVar5 * 0x1c;
      insert_into_timeout_queue_10011644((int *)(DAT_10011cf4/*ROM*/ + iVar2 + *(int *)(caller_r14 + -4)));
      *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar2 + -0x14) = *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar2 + -0xc);
      insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + iVar2 + *(int *)(caller_r14 + -4)));
      iVar2 = DAT_10011cf4/*ROM*/ + iVar2;
      if ((*(ushort *)(iVar2 + -0xe) & 2) == 0) {
        piVar6 = *(int **)(caller_r14 + -0xc);
      }
      else {
        pcVar4 = *(code **)(iVar2 + -8);
        uVar3 = *(uint32_t *)(iVar2 + -4);
        (*(code *)0x105370b0/*ROM*/)(iVar5);
        (*pcVar4)(uVar3);
        (*(code *)0x105370be/*ROM*/)(iVar5);
        piVar6 = *(int **)(caller_r14 + -0xc);
      }
    }
    else {
      iVar2 = iVar5 * 0x18;
      insert_into_timeout_queue_10011644((int *)(**(int **)(caller_r14 + -0x10) + iVar2 + *(int *)(caller_r14 + -8)));
      iVar1 = **(int **)(caller_r14 + -0x10) + iVar2;
      *(int *)(iVar1 + -0x18) = iVar1 + *(int *)(caller_r14 + -8);
      iVar2 = iVar2 + **(int **)(caller_r14 + -0x10);
      pcVar4 = *(code **)(iVar2 + -8);
      uVar3 = *(uint32_t *)(iVar2 + -4);
      lens_fw_update_stub_105370cc(iVar5);
      (*pcVar4)(uVar3);
      lens_fw_update_stub_105370da(iVar5);
      piVar6 = *(int **)(caller_r14 + -0xc);
    }
    r1_in = (int *)*piVar6;
  } while (r1_in != piVar6);
  return 0;
}
