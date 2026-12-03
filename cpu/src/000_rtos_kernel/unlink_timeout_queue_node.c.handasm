/* @k10d unlink_timeout_queue_node @ 0x1000df5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

void unlink_timeout_queue_node(void)

{
  int iVar1;
  short sVar2;
  int iVar3;
  int caller_r8;
  int *caller_r9;
  int caller_r10;
  int iVar4;
  
  remove_task_from_timeout_queue_1001166c((short)caller_r8);
  iVar1 = caller_r8 * 0x44;
  sVar2 = *(short *)(iVar1 + 0x6a001be8);
  if (sVar2 == -1) {
    iVar3 = *caller_r9 + caller_r10;
    iVar4 = -0xc;
  }
  else {
    iVar3 = sVar2 * 0x44 + 0x6a001be8;
    iVar4 = 2;
  }
  *(uint16_t *)(iVar4 + iVar3) = 0xffff;
  *(short *)(*caller_r9 + caller_r10 + -0xe) = sVar2;
  if ((*(byte *)(iVar1 + 0x6a001c06) & 8) == 0) {
    *(uint8_t *)(iVar1 + 0x6a001c06) = 2;
    ready_list_insert((short)caller_r8);
  }
  else {
    *(uint8_t *)(iVar1 + 0x6a001c06) = 8;
  }
  return;
}
