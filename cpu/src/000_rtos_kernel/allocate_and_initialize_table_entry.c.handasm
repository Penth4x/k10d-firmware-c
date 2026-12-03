/* @k10d allocate_and_initialize_table_entry @ 0x1000d7be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_initialize_table_entry(void)

{
  short sVar1;
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  int caller_r9;
  uint16_t *caller_r10;
  
  do {
    sVar1 = (short)r0_in;
    r0_in = (int)(short)(sVar1 + 1);
    if (*caller_r8 <= r0_in) goto conditionally_initialize_list_node;
  } while (*(short *)(r0_in * 0xc + r3_in) != -2);
  caller_r9 = (int)(short)(sVar1 + 2);
conditionally_initialize_list_node:
  if (r0_in < r1_in) {
    write_timeout_queue_node((short)caller_r9,caller_r10);
  }
  else {
    caller_r9 = E_NOID;
  }
  return caller_r9;
}
