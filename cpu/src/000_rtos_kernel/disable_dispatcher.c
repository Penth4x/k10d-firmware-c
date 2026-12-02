/* @k10d disable_dispatcher @ 0x1000e5e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void disable_dispatcher(void)

{
  int caller_r8;
  int caller_r9;
  int iVar1;
  int caller_r10;
  
  do {
    iVar1 = caller_r9;
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8),0);
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8 + 4),0);
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8 + 8),0);
    caller_r8 = caller_r8 + 0xc;
    caller_r9 = iVar1 + -3;
  } while (-1 < iVar1 + -3);
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r8 + 0x6a003778),0);
    caller_r8 = caller_r8 + 4;
  }
  return;
}
