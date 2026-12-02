/* @k10d forward_event_to_sram @ 0x1000db7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void forward_event_to_sram(void)

{
  ushort *caller_r8;
  int caller_r9;
  int caller_r14;
  
  initialize_task_control_block_1000f994((short)caller_r9,caller_r8,*(uint32_t *)(caller_r14 + -4));
  if ((*caller_r8 & 2) == 0) {
    *(uint8_t *)(caller_r9 * 0x44 + 0x6a001c06) = 0x10;
  }
  else {
    cre_tsk_insert_setup();
  }
  return;
}
