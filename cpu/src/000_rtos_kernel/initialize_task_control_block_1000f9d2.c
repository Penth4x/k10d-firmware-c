/* @k10d initialize_task_control_block_1000f9d2 @ 0x1000f9d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_task_control_block_1000f9d2(uint32_t param_1,int param_2,uint32_t param_3)

{
  int r0_in;
  
  *(uint32_t *)(r0_in + 0x10) = param_3;
  *(uint32_t *)(r0_in + 0x14) = *(uint32_t *)(param_2 + 0x10);
  *(uint16_t *)(r0_in + 0x1a) = *(uint16_t *)(param_2 + 0xc);
  *(uint32_t *)(r0_in + 0x40) = *(uint32_t *)(param_2 + 4);
  *(uint16_t *)(r0_in + 0x2c) = 0;
  kernel_stub_noop();
  return;
}
