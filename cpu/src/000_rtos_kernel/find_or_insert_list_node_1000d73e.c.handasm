/* @k10d find_or_insert_list_node_1000d73e @ 0x1000d73e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_or_insert_list_node_1000d73e(void)

{
  short sVar1;
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  ushort *caller_r9;
  int caller_r10;
  
  do {
    sVar1 = (short)r0_in;
    r0_in = (int)(short)(sVar1 + 1);
    if (*caller_r8 <= r0_in) goto conditional_initialize_list_node_1000d74a;
  } while (*(int *)(r0_in * 0x1c + r3_in) != 0);
  caller_r10 = (int)(short)(sVar1 + 2);
conditional_initialize_list_node_1000d74a:
  if (r0_in < r1_in) {
    insert_into_timeout_queue_1000f6b4((short)caller_r10,caller_r9);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
