/* @k10d ena_dsp @ 0x1000e5b2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_ready_queue)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Clears a scheduler flag and initializes the ready-queue structure at 0x6a003778 based
 *   on a global count.
 * summary:
 *   Calls clear_kernel_flag to clear a scheduler flag. Computes a value from DAT_10011d4a
 *   and conditionally calls store_word_to_pointer_1000d41a to write zero to 0x6a003778. The
 *   logic appears to initialize or reset the ready-queue structure during kernel setup.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ena_dsp(void)

{
  int iVar1;
  int iVar2;
  
  clear_kernel_flag();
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
