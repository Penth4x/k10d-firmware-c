/* @k10d clear_interrupt_flag @ 0x1000f612
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_interrupt_flag(void)

{
  int r1_in;
  uint uVar1;
  uint uVar2;
  int iVar3;
  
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
