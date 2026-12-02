/* @k10d initialize_queue_node_1000f858 @ 0x1000f858
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_queue_node_1000f858(int param_1,int param_2,int param_3)

{
  int r0_in;
  int r2_in;
  int *r3_in;
  int iVar1;
  
  *(uint32_t *)(*r3_in + param_1 + -0xc) = *(uint32_t *)(param_2 + 0xc);
  *(int *)(*r3_in + param_1 + -0x10) = r2_in * *(int *)(param_2 + 0xc);
  *(int *)(*r3_in + param_1 + -8) = param_3;
  *(int *)(*r3_in + param_1 + -0x1c) = param_3;
  *(int *)(*r3_in + param_1 + -0x18) = param_3;
  *(int *)(*r3_in + param_1 + -4) = param_3 + r0_in * 4;
  **(int **)(*r3_in + param_1 + -0x1c) = *r3_in + param_1 + -0x1c;
  *(int *)(*(int *)(*r3_in + param_1 + -0x1c) + 4) = *r3_in + param_1 + -0x1c;
  *(uint32_t *)(*(int *)(*r3_in + param_1 + -0x1c) + 8) = 0;
  *(int *)(*(int *)(*r3_in + param_1 + -0x1c) + 0xc) = r2_in;
  iVar1 = *(int *)(*r3_in + param_1 + -0x1c);
  *(int *)(r0_in * 4 + iVar1 + -4) = iVar1;
  *(uint32_t *)(*(int *)(*r3_in + param_1 + -4) + r2_in * 4) = 0x80000000/*SDRAM*/;
  return;
}
