/* @k10d FUN_1000e634 @ 0x1000e634
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void FUN_1000e634(void)

{
  int caller_r8;
  int caller_r9;
  int caller_r10;
  
  while( true ) {
    caller_r9 = caller_r9 + -1;
    caller_r8 = caller_r8 + 4;
    if (caller_r9 < 0) break;
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8),0);
  }
  return;
}
