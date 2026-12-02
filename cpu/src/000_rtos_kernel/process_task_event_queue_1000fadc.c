/* @k10d process_task_event_queue_1000fadc @ 0x1000fadc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_task_event_queue_1000fadc(uint32_t param_1,uint32_t param_2)

{
  short sVar1;
  int iVar2;
  uint32_t *puVar3;
  int iVar4;
  uint32_t uVar5;
  int caller_r9;
  code *pcVar6;
  short *caller_r10;
  int iVar7;
  int caller_r11;
  uint32_t *puVar8;
  int caller_r14;
  
  do {
    act_tsk(caller_r9,param_2);
    lens_fw_update_stub_105370a2(caller_r9);
    sVar1 = *caller_r10;
    caller_r9 = (int)sVar1;
    if (caller_r9 == -1) {
process_timeout_queue_1000fb04:
      *(uint8_t **)(caller_r14 + -0xc) = &DAT_6a0036bc;
      puVar3 = (uint32_t *)(_DAT_6a0036bc);
      if (_DAT_6a0036bc != (uint32_t)((uint32_t *)&DAT_6a0036bc)) {
        *(uint32_t **)(caller_r14 + -0x10) = &DAT_10011cf0/*ROM*/;
        *(uint32_t *)(caller_r14 + -8) = 0xffffffe8;
        *(uint32_t *)(caller_r14 + -4) = E_ILUSE;
        do {
          iVar7 = (int)*(short *)(puVar3 + 3);
          if (puVar3[2] != 0) {
            puVar3[2] = puVar3[2] + -1;
            return 0;
          }
          if ((*(ushort *)((int)puVar3 + 0xe) & 8) == 0) {
            iVar4 = iVar7 * 0x1c;
            insert_into_timeout_queue_10011644((int *)(DAT_10011cf4/*ROM*/ + iVar4 + *(int *)(caller_r14 + -4)));
            *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4 + -0x14) =
                 *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4 + -0xc);
            insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + iVar4 + *(int *)(caller_r14 + -4)));
            iVar4 = DAT_10011cf4/*ROM*/ + iVar4;
            if ((*(ushort *)(iVar4 + -0xe) & 2) == 0) {
              puVar8 = *(uint32_t **)(caller_r14 + -0xc);
            }
            else {
              pcVar6 = *(code **)(iVar4 + -8);
              uVar5 = *(uint32_t *)(iVar4 + -4);
              (*(code *)0x105370b0/*ROM*/)(iVar7);
              (*pcVar6)(uVar5);
              (*(code *)0x105370be/*ROM*/)(iVar7);
              puVar8 = *(uint32_t **)(caller_r14 + -0xc);
            }
          }
          else {
            iVar4 = iVar7 * 0x18;
            insert_into_timeout_queue_10011644((int *)(**(int **)(caller_r14 + -0x10) + iVar4 + *(int *)(caller_r14 + -8)));
            iVar2 = **(int **)(caller_r14 + -0x10) + iVar4;
            *(int *)(iVar2 + -0x18) = iVar2 + *(int *)(caller_r14 + -8);
            iVar4 = iVar4 + **(int **)(caller_r14 + -0x10);
            pcVar6 = *(code **)(iVar4 + -8);
            uVar5 = *(uint32_t *)(iVar4 + -4);
            lens_fw_update_stub_105370cc(iVar7);
            (*pcVar6)(uVar5);
            lens_fw_update_stub_105370da(iVar7);
            puVar8 = *(uint32_t **)(caller_r14 + -0xc);
          }
          puVar3 = (uint32_t *)*puVar8;
        } while (puVar3 != puVar8);
      }
      return 0;
    }
    iVar7 = caller_r9 * 0x44 + caller_r11;
    if (*(int *)(iVar7 + 0x34) != 0) {
      *(int *)(iVar7 + 0x34) = *(int *)(iVar7 + 0x34) + -1;
      goto process_timeout_queue_1000fb04;
    }
    lens_fw_update_stub_10537094();
    remove_task_from_timeout_queue_1001166c(sVar1);
    if ((*(byte *)(iVar7 + 0x1e) & 8) == 0) {
      *(uint8_t *)(iVar7 + 0x1e) = 2;
      if ((*(char *)(iVar7 + 0x1f) == '\0') || (*(char *)(iVar7 + 0x1f) == '\x01')) {
        ready_list_insert(sVar1);
      }
    }
    else {
      *(uint8_t *)(iVar7 + 0x1e) = 8;
    }
    if (*(char *)(iVar7 + 0x1f) == '\0') {
      *(uint16_t *)(iVar7 + 0x2e) = 0;
      param_2 = E_TMOUT;
    }
    else if (*(char *)(iVar7 + 0x1f) == '\x01') {
      param_2 = 0;
    }
    else {
      remove_node_from_queue((int)*(short *)(iVar7 + 0x20),caller_r9,0);
      param_2 = E_TMOUT;
    }
  } while( true );
}
