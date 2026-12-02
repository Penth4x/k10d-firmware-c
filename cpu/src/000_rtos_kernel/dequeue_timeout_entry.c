/* @k10d dequeue_timeout_entry @ 0x1000deec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

void dequeue_timeout_entry(short param_1)

{
  int iVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = param_1 * 0xe;
  sVar3 = *(short *)(DAT_10011d04/*ROM*/ + iVar1 + -0xe);
  iVar5 = (int)sVar3;
  if (iVar5 != -1) {
    *(short *)(DAT_10011d04/*ROM*/ + iVar1 + -2) = sVar3;
    insert_into_timeout_queue_1000fc60(sVar3,param_1);
    iVar4 = DAT_10011d04/*ROM*/ + iVar1;
    if ((*(short *)(iVar4 + -6) == 3) &&
       (*(short *)(iVar4 + -4) < *(short *)(iVar5 * 0x44 + 0x6a001c00))) {
      *(uint16_t *)(iVar5 * 0x44 + 0x6a001c00) = *(uint16_t *)(iVar4 + -4);
    }
    remove_task_from_timeout_queue_1001166c(sVar3);
    iVar5 = iVar5 * 0x44;
    sVar2 = *(short *)(iVar5 + 0x6a001be8);
    if (sVar2 == -1) {
      iVar4 = DAT_10011d04/*ROM*/ + iVar1;
      iVar6 = -0xc;
    }
    else {
      iVar4 = sVar2 * 0x44 + 0x6a001be8;
      iVar6 = 2;
    }
    *(uint16_t *)(iVar6 + iVar4) = 0xffff;
    *(short *)(DAT_10011d04/*ROM*/ + iVar1 + -0xe) = sVar2;
    if ((*(byte *)(iVar5 + 0x6a001c06) & 8) == 0) {
      *(uint8_t *)(iVar5 + 0x6a001c06) = 2;
      ready_list_insert(sVar3);
    }
    else {
      *(uint8_t *)(iVar5 + 0x6a001c06) = 8;
    }
  }
  return;
}
