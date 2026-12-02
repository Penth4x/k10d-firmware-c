/* @k10d wake_task_from_wait @ 0x1000df88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void wake_task_from_wait(void)

{
  int r0_in;
  int r1_in;
  int r2_in;
  int r3_in;
  short caller_r8;
  int *caller_r9;
  int caller_r10;
  
  *(uint16_t *)(r1_in * r0_in + r3_in + 2) = 0xffff;
  *(short *)(*caller_r9 + caller_r10 + -0xe) = (short)r1_in;
  if ((*(byte *)(r2_in + 0x1e) & 8) == 0) {
    *(uint8_t *)(r2_in + 0x1e) = 2;
    ready_list_insert(caller_r8);
  }
  else {
    *(uint8_t *)(r2_in + 0x1e) = 8;
  }
  return;
}
