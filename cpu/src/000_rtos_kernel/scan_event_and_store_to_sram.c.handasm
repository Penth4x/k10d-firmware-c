/* @k10d scan_event_and_store_to_sram @ 0x1000db44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int scan_event_and_store_to_sram(int param_1)

{
  int r0_in;
  int r1_in;
  int r2_in;
  int r3_in;
  int iVar1;
  ushort *caller_r8;
  int caller_r9;
  int caller_r14;
  
  do {
    r1_in = r1_in + 0x44;
    r3_in = r3_in + 1;
    if (r0_in < r1_in) goto dispatch_event_to_sram_or_heap;
  } while (*(short *)(param_1 + r1_in) != -2);
  caller_r9 = (int)(short)r3_in;
dispatch_event_to_sram_or_heap:
  if (r2_in < r3_in) {
    caller_r9 = E_NOID;
  }
  else if ((*(int *)(caller_r14 + -4) == 0) &&
          (iVar1 = allocate_kernel_memory_block(*(uint *)(caller_r8 + 8),(uint32_t *)(caller_r14 + -4)), iVar1 != 1)
          ) {
    caller_r9 = E_NOMEM;
  }
  else {
    initialize_task_control_block_1000f994((short)caller_r9,caller_r8,*(uint32_t *)(caller_r14 + -4));
    if ((*caller_r8 & 2) == 0) {
      *(uint8_t *)(caller_r9 * 0x44 + 0x6a001c06) = 0x10;
    }
    else {
      cre_tsk_insert_setup();
    }
  }
  return caller_r9;
}
