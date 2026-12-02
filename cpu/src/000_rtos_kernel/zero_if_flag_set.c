/* @k10d zero_if_flag_set @ 0x1000e76c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t zero_if_flag_set(uint32_t param_1)

{
  if (DAT_6a003aa8 == '\0') {
    param_1 = 0;
  }
  return param_1;
}
