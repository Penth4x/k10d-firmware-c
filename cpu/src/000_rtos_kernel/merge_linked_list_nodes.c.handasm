/* @k10d merge_linked_list_nodes @ 0x1000fa74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t merge_linked_list_nodes(void)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  int caller_r8;
  int iVar4;
  int caller_r9;
  code *pcVar5;
  short *caller_r10;
  int iVar6;
  int caller_r11;
  uint32_t *puVar7;
  int caller_r14;
  
  while( true ) {
    remove_task_from_timeout_queue_1001166c((short)caller_r9);
    if ((*(byte *)(caller_r8 + 0x1e) & 8) == 0) {
      *(uint8_t *)(caller_r8 + 0x1e) = 2;
      if ((*(char *)(caller_r8 + 0x1f) == '\0') || (*(char *)(caller_r8 + 0x1f) == '\x01')) {
        ready_list_insert((short)caller_r9);
      }
    }
    else {
      *(uint8_t *)(caller_r8 + 0x1e) = 8;
    }
    if (*(char *)(caller_r8 + 0x1f) == '\0') {
      *(uint16_t *)(caller_r8 + 0x2e) = 0;
      uVar3 = E_TMOUT;
    }
    else if (*(char *)(caller_r8 + 0x1f) == '\x01') {
      uVar3 = 0;
    }
    else {
      remove_node_from_queue((int)*(short *)(caller_r8 + 0x20),caller_r9,0);
      uVar3 = E_TMOUT;
    }
    act_tsk(caller_r9,uVar3);
    lens_fw_update_stub_105370a2(caller_r9);
    caller_r9 = (int)*caller_r10;
    if (caller_r9 == -1) goto process_timeout_queue_1000fb04;
    caller_r8 = caller_r9 * 0x44 + caller_r11;
    if (*(int *)(caller_r8 + 0x34) != 0) break;
    lens_fw_update_stub_10537094();
  }
  *(int *)(caller_r8 + 0x34) = *(int *)(caller_r8 + 0x34) + -1;
process_timeout_queue_1000fb04:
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
        iVar4 = iVar6 * 0x1c;
        insert_into_timeout_queue_10011644((int *)(DAT_10011cf4/*ROM*/ + iVar4 + *(int *)(caller_r14 + -4)));
        *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4 + -0x14) = *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4 + -0xc)
        ;
        insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4 + *(int *)(caller_r14 + -4)));
        iVar4 = DAT_10011cf4/*ROM*/ + iVar4;
        if ((*(ushort *)(iVar4 + -0xe) & 2) == 0) {
          puVar7 = *(uint32_t **)(caller_r14 + -0xc);
        }
        else {
          pcVar5 = *(code **)(iVar4 + -8);
          uVar3 = *(uint32_t *)(iVar4 + -4);
          (*(code *)0x105370b0/*ROM*/)(iVar6);
          (*pcVar5)(uVar3);
          (*(code *)0x105370be/*ROM*/)(iVar6);
          puVar7 = *(uint32_t **)(caller_r14 + -0xc);
        }
      }
      else {
        iVar4 = iVar6 * 0x18;
        insert_into_timeout_queue_10011644((int *)(**(int **)(caller_r14 + -0x10) + iVar4 + *(int *)(caller_r14 + -8)));
        iVar1 = **(int **)(caller_r14 + -0x10) + iVar4;
        *(int *)(iVar1 + -0x18) = iVar1 + *(int *)(caller_r14 + -8);
        iVar4 = iVar4 + **(int **)(caller_r14 + -0x10);
        pcVar5 = *(code **)(iVar4 + -8);
        uVar3 = *(uint32_t *)(iVar4 + -4);
        lens_fw_update_stub_105370cc(iVar6);
        (*pcVar5)(uVar3);
        lens_fw_update_stub_105370da(iVar6);
        puVar7 = *(uint32_t **)(caller_r14 + -0xc);
      }
      puVar2 = (uint32_t *)*puVar7;
    } while (puVar2 != puVar7);
  }
  return 0;
}
