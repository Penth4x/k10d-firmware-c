/* @k10d initialize_scheduler_state @ 0x1000e5ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_scheduler_state(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (DAT_10011d4a/*ROM*/ + 1) * 8 + 3;
  iVar1 = (int)(((uint)(iVar1 >> 1) >> 0x1e) + iVar1) >> 2;
  if (-1 < iVar1) {
    iVar1 = iVar1 + -2;
    iVar2 = 0;
    if (2 < iVar1) {
      do {
        store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003778),0);
        store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a00377c),0);
        store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003780),0);
        iVar1 = iVar1 + -3;
        iVar2 = iVar2 + 0xc;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      store_word_to_pointer_1000d41a((uint32_t *)(iVar2 + 0x6a003778),0);
      iVar2 = iVar2 + 4;
    }
  }
  return;
}
