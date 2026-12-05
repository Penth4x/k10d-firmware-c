/* @k10d clear_flag_and_call_empty @ 0x1000e64e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void clear_flag_and_call_empty(void)

{
  DAT_6a003aa8 = 0;
  empty_kernel_stub_1000d320(task_ctx_table[0]);
  return;
}
