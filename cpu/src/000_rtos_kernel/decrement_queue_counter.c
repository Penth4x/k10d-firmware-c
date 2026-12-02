/* @k10d decrement_queue_counter @ 0x1000fc18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t decrement_queue_counter(void)

{
  int r0_in;
  int r1_in;
  
  *(int *)(r1_in + 8) = r0_in + -1;
  return 0;
}
