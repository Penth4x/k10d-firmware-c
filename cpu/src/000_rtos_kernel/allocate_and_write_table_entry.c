/* @k10d allocate_and_write_table_entry @ 0x1000d9e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_write_table_entry(void)

{
  short sVar1;
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  uint16_t *caller_r9;
  int caller_r10;
  
  do {
    sVar1 = (short)r0_in;
    r0_in = (int)(short)(sVar1 + 1);
    if (*caller_r8 <= r0_in) goto conditional_write_table_record;
  } while (*(short *)(r0_in * 0xe + r3_in) != -2);
  caller_r10 = (int)(short)(sVar1 + 2);
conditional_write_table_record:
  if (r0_in < r1_in) {
    initialize_queue_node_1000f904((short)caller_r10,caller_r9);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
