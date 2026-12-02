/* @k10d allocate_heap_block_1000e8b8 @ 0x1000e8b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t allocate_heap_block_1000e8b8(int *param_1,int param_2,uint param_3,int param_4)

{
  int r0_in;
  int *r1_in;
  int *r2_in;
  int r3_in;
  uint32_t uVar1;
  int iVar2;
  
  if (r0_in == 0) {
    *r1_in = r3_in;
    param_4 = param_4 * 0x20;
    if (r3_in == *r2_in + param_4 + -0x1c) {
      *(int **)(*r2_in + param_4 + -0x18) = r1_in;
    }
    else {
      *(int **)(r3_in + 4) = r1_in;
    }
    *param_1 = param_2;
    *(uint *)(*(int *)(*r2_in + param_4 + -4) + *(int *)(param_2 + 8) * 4) = param_3 | 0xc0000000;
    iVar2 = *(int *)(*r2_in + param_4 + -4) + *(int *)(param_2 + 8) * 4;
    *(uint *)(param_3 * 4 + iVar2) = *(uint *)(param_3 * 4 + iVar2) | 0x40000000;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
