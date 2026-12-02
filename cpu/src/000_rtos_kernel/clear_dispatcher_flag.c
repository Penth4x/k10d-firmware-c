/* @k10d clear_dispatcher_flag @ 0x1000e626
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void clear_dispatcher_flag(void)

{
  int caller_r8;
  int caller_r9;
  int caller_r10;
  
  do {
    store_word_to_pointer_1000d41a((uint32_t *)(caller_r10 + caller_r8),0);
    caller_r9 = caller_r9 + -1;
    caller_r8 = caller_r8 + 4;
  } while (-1 < caller_r9);
  return;
}
