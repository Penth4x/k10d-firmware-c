/* @k10d process_task_event_queue_1000faf4 @ 0x1000faf4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_task_event_queue_1000faf4(void)

{
  int r0_in;
  int iVar1;
  uint32_t *puVar2;
  int caller_r8;
  int iVar3;
  uint32_t uVar4;
  code *pcVar5;
  int iVar6;
  uint32_t *puVar7;
  int caller_r14;
  
  *(int *)(caller_r8 + 0x34) = r0_in + -1;
  *(uint8_t **)(caller_r14 + -0xc) = &DAT_6a0036bc;
  puVar2 = (uint32_t *)(_DAT_6a0036bc);
  if (_DAT_6a0036bc != (uint32_t)((uint32_t *)&DAT_6a0036bc)) {
    *(uint32_t **)(caller_r14 + -0x10) = &DAT_10011cf0/*ROM*/;
    *(uint32_t *)(caller_r14 + -8) = 0xffffffe8;
    *(uint32_t *)(caller_r14 + -4) = E_ILUSE;
    do {
      iVar6 = (int)*(short *)(puVar2 + 3);
      if (puVar2[2] != 0) {
        puVar2[2] = puVar2[2] + -1;
        return 0;
      }
      if ((*(ushort *)((int)puVar2 + 0xe) & 8) == 0) {
        iVar3 = iVar6 * 0x1c;
        insert_into_timeout_queue_10011644((int *)(DAT_10011cf4/*ROM*/ + iVar3 + *(int *)(caller_r14 + -4)));
        *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar3 + -0x14) = *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar3 + -0xc)
        ;
        insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + iVar3 + *(int *)(caller_r14 + -4)));
        iVar3 = DAT_10011cf4/*ROM*/ + iVar3;
        if ((*(ushort *)(iVar3 + -0xe) & 2) == 0) {
          puVar7 = *(uint32_t **)(caller_r14 + -0xc);
        }
        else {
          pcVar5 = *(code **)(iVar3 + -8);
          uVar4 = *(uint32_t *)(iVar3 + -4);
          (*(code *)0x105370b0/*ROM*/)(iVar6);
          (*pcVar5)(uVar4);
          (*(code *)0x105370be/*ROM*/)(iVar6);
          puVar7 = *(uint32_t **)(caller_r14 + -0xc);
        }
      }
      else {
        iVar3 = iVar6 * 0x18;
        insert_into_timeout_queue_10011644((int *)(**(int **)(caller_r14 + -0x10) + iVar3 + *(int *)(caller_r14 + -8)));
        iVar1 = **(int **)(caller_r14 + -0x10) + iVar3;
        *(int *)(iVar1 + -0x18) = iVar1 + *(int *)(caller_r14 + -8);
        iVar3 = iVar3 + **(int **)(caller_r14 + -0x10);
        pcVar5 = *(code **)(iVar3 + -8);
        uVar4 = *(uint32_t *)(iVar3 + -4);
        lens_fw_update_stub_105370cc(iVar6);
        (*pcVar5)(uVar4);
        lens_fw_update_stub_105370da(iVar6);
        puVar7 = *(uint32_t **)(caller_r14 + -0xc);
      }
      puVar2 = (uint32_t *)*puVar7;
    } while (puVar2 != puVar7);
  }
  return 0;
}
