/* @k10d process_timeout_queue_1000fa44 @ 0x1000fa44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_timeout_queue_1000fa44(void)

{
  short sVar1;
  int iVar2;
  uint32_t *puVar3;
  uint32_t uVar4;
  int iVar5;
  code *pcVar6;
  int iVar7;
  uint32_t *puVar8;
  int caller_r14;
  
  sVar1 = _DAT_6a0036c4;
  do {
    iVar7 = (int)sVar1;
    _DAT_6a0036c4 = sVar1;
    if (iVar7 == -1) {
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
            iVar5 = iVar7 * 0x1c;
            insert_into_timeout_queue_10011644((int *)(DAT_10011cf4/*ROM*/ + iVar5 + *(int *)(caller_r14 + -4)));
            *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar5 + -0x14) =
                 *(uint32_t *)(DAT_10011cf4/*ROM*/ + iVar5 + -0xc);
            insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + iVar5 + *(int *)(caller_r14 + -4)));
            iVar5 = DAT_10011cf4/*ROM*/ + iVar5;
            if ((*(ushort *)(iVar5 + -0xe) & 2) == 0) {
              puVar8 = *(uint32_t **)(caller_r14 + -0xc);
            }
            else {
              pcVar6 = *(code **)(iVar5 + -8);
              uVar4 = *(uint32_t *)(iVar5 + -4);
              (*(code *)0x105370b0/*ROM*/)(iVar7);
              (*pcVar6)(uVar4);
              (*(code *)0x105370be/*ROM*/)(iVar7);
              puVar8 = *(uint32_t **)(caller_r14 + -0xc);
            }
          }
          else {
            iVar5 = iVar7 * 0x18;
            insert_into_timeout_queue_10011644((int *)(**(int **)(caller_r14 + -0x10) + iVar5 + *(int *)(caller_r14 + -8)));
            iVar2 = **(int **)(caller_r14 + -0x10) + iVar5;
            *(int *)(iVar2 + -0x18) = iVar2 + *(int *)(caller_r14 + -8);
            iVar5 = iVar5 + **(int **)(caller_r14 + -0x10);
            pcVar6 = *(code **)(iVar5 + -8);
            uVar4 = *(uint32_t *)(iVar5 + -4);
            lens_fw_update_stub_105370cc(iVar7);
            (*pcVar6)(uVar4);
            lens_fw_update_stub_105370da(iVar7);
            puVar8 = *(uint32_t **)(caller_r14 + -0xc);
          }
          puVar3 = (uint32_t *)*puVar8;
        } while (puVar3 != puVar8);
      }
      return 0;
    }
    iVar5 = iVar7 * 0x44;
    if (*(int *)(iVar5 + 0x6a001c1c) != 0) {
      *(int *)(iVar5 + 0x6a001c1c) = *(int *)(iVar5 + 0x6a001c1c) + -1;
      goto process_timeout_queue_1000fb04;
    }
    lens_fw_update_stub_10537094();
    remove_task_from_timeout_queue_1001166c(sVar1);
    if ((*(byte *)(iVar5 + 0x6a001c06) & 8) == 0) {
      *(uint8_t *)(iVar5 + 0x6a001c06) = 2;
      if ((*(char *)(iVar5 + 0x6a001c07) == '\0') || (*(char *)(iVar5 + 0x6a001c07) == '\x01')) {
        ready_list_insert(sVar1);
      }
    }
    else {
      *(uint8_t *)(iVar5 + 0x6a001c06) = 8;
    }
    if (*(char *)(iVar5 + 0x6a001c07) == '\0') {
      *(uint16_t *)(iVar5 + 0x6a001c16) = 0;
      uVar4 = E_TMOUT;
    }
    else if (*(char *)(iVar5 + 0x6a001c07) == '\x01') {
      uVar4 = 0;
    }
    else {
      remove_node_from_queue((int)*(short *)(iVar5 + 0x6a001c08),iVar7,0);
      uVar4 = E_TMOUT;
    }
    act_tsk(iVar7,uVar4);
    lens_fw_update_stub_105370a2(iVar7);
    sVar1 = _DAT_6a0036c4;
  } while( true );
}
