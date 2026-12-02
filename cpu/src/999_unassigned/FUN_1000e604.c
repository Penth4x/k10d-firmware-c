/* @k10d FUN_1000e604 @ 0x1000e604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void FUN_1000e604(void)

{
  int caller_r8;
  int iVar1;
  int caller_r9;
  int caller_r10;
  
  while( true ) {
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8 + 4),0);
    iVar1 = caller_r8 + 8;
    if (caller_r9 + -3 < 0) break;
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + iVar1),0);
    caller_r8 = caller_r8 + 0xc;
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8),0);
    caller_r9 = caller_r9 + -3;
  }
  while (caller_r9 = caller_r9 + -1, -1 < caller_r9) {
    store_word_to_pointer_1000d41a((uint32_t *)(iVar1 + 0x6a003778),0);
    iVar1 = iVar1 + 4;
  }
  return;
}
