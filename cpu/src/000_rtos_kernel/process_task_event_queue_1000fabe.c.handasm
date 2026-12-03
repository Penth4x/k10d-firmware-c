/* @k10d process_task_event_queue_1000fabe @ 0x1000fabe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_task_event_queue_1000fabe(void)

{
  short sVar1;
  uint r0_in;
  int iVar2;
  uint32_t *puVar3;
  uint32_t uVar4;
  int caller_r8;
  int iVar5;
  int caller_r9;
  code *pcVar6;
  short *caller_r10;
  int iVar7;
  int caller_r11;
  uint32_t *puVar8;
  int caller_r14;
  
code_r0x1000fabe:
  if (r0_in == 1) {
    uVar4 = 0;
  }
  else {
    remove_node_from_queue((int)*(short *)(caller_r8 + 0x20),caller_r9,0);
    uVar4 = E_TMOUT;
  }
  do {
    act_tsk(caller_r9,uVar4);
    lens_fw_update_stub_105370a2(caller_r9);
    sVar1 = *caller_r10;
    caller_r9 = (int)sVar1;
    if (caller_r9 == -1) {
process_timeout_queue_1000fb04:
      *(uint8_t **)(caller_r14 + -0xc) = &DAT_6a0036bc;
      puVar3 = (uint32_t *)(_DAT_6a0036bc);
      if (_DAT_6a0036bc == (uint32_t)((uint32_t *)&DAT_6a0036bc)) {
        return 0;
      }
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
      return 0;
    }
    caller_r8 = caller_r9 * 0x44 + caller_r11;
    if (*(int *)(caller_r8 + 0x34) != 0) {
      *(int *)(caller_r8 + 0x34) = *(int *)(caller_r8 + 0x34) + -1;
      goto process_timeout_queue_1000fb04;
    }
    lens_fw_update_stub_10537094();
    remove_task_from_timeout_queue_1001166c(sVar1);
    if ((*(byte *)(caller_r8 + 0x1e) & 8) == 0) {
      *(uint8_t *)(caller_r8 + 0x1e) = 2;
      if ((*(char *)(caller_r8 + 0x1f) == '\0') || (*(char *)(caller_r8 + 0x1f) == '\x01')) {
        ready_list_insert(sVar1);
      }
    }
    else {
      *(uint8_t *)(caller_r8 + 0x1e) = 8;
    }
    r0_in = (uint)*(byte *)(caller_r8 + 0x1f);
    if (r0_in != 0) goto code_r0x1000fabe;
    *(uint16_t *)(caller_r8 + 0x2e) = 0;
    uVar4 = E_TMOUT;
  } while( true );
}
