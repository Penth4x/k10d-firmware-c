/* @k10d unlink_task_from_ready_list_1000f5f4 @ 0x1000f5f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void unlink_task_from_ready_list_1000f5f4(int param_1,int param_2)

{
  int r1_in;
  uint uVar1;
  uint16_t r2_in;
  int r3_in;
  uint uVar2;
  int iVar3;
  
  if (r3_in == -1) {
    *(uint16_t *)((r1_in + -1) * 4 + 0x6a0036d0) = r2_in;
  }
  else {
    *(uint16_t *)(r3_in * param_2 + param_1) = r2_in;
  }
  uVar1 = r1_in - 1;
  if (*(short *)(uVar1 * 4 + 0x6a0036d2) == -1) {
    iVar3 = ((int)uVar1 >> 5) * 4;
    uVar2 = *(uint *)(iVar3 + 0x6a003750) & (0x80000000U >> (uVar1 & 0x1f) ^ 0xffffffff);
    *(uint *)(iVar3 + 0x6a003750) = uVar2;
    if (uVar2 == 0) {
      _DAT_6a003754 = _DAT_6a003754 & (0x80000000U >> ((int)uVar1 >> 5 & 0x1fU) ^ 0xffffffff);
    }
  }
  reschedule_raise_dicr();
  return;
}
