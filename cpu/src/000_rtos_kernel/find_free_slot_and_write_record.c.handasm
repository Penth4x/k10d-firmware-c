/* @k10d find_free_slot_and_write_record @ 0x1000da8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_slot_and_write_record(int param_1)

{
  short sVar1;
  int r1_in;
  int r2_in;
  short *r3_in;
  uint16_t *caller_r8;
  int caller_r10;
  
  do {
    sVar1 = (short)r1_in;
    r1_in = (int)(short)(sVar1 + 1);
    if (*r3_in <= r1_in) goto conditional_write_event_record;
  } while (*(short *)(r1_in * 10 + param_1) != -2);
  caller_r10 = (int)(short)(sVar1 + 2);
conditional_write_event_record:
  if (r1_in < r2_in) {
    write_task_control_block_entry((short)caller_r10,caller_r8);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
