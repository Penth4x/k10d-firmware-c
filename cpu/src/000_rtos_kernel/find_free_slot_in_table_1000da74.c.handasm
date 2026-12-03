/* @k10d find_free_slot_in_table_1000da74 @ 0x1000da74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_slot_in_table_1000da74(int param_1)

{
  int r1_in;
  int r2_in;
  short *r3_in;
  uint16_t *caller_r8;
  int caller_r10;
  
  do {
    if (*(short *)(r1_in * 10 + param_1) == -2) {
      caller_r10 = (int)(short)((short)r1_in + 1);
      break;
    }
    r1_in = (int)(short)((short)r1_in + 1);
  } while (r1_in < *r3_in);
  if (r1_in < r2_in) {
    write_task_control_block_entry((short)caller_r10,caller_r8);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
