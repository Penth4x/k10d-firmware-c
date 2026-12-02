/* @k10d write_word_to_memory @ 0x1000e6c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_word_to_memory(void)

{
  int caller_r8;
  uint32_t caller_r9;
  
  store_word_to_pointer_1000d41a((uint32_t *)(caller_r8 + 0x6a003778),caller_r9);
  return;
}
