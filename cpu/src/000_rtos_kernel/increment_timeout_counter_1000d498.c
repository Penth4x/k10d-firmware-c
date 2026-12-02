/* @k10d increment_timeout_counter @ 0x1000d498
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void increment_timeout_counter(int *param_1)

{
  uint uVar1;
  
  uVar1 = param_1[1];
  param_1[1] = uVar1 + 1;
  *param_1 = *param_1 + (uint)(0xfffffffe < uVar1);
  return;
}
