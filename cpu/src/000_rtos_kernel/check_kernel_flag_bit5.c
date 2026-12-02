/* @k10d check_kernel_flag_bit5 @ 0x1000d36a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_kernel_flag_bit5(void)

{
  if ((*(uint *)(_DAT_6a003774 + 0x4c) & 0x20) != 0) {
    return 0;
  }
  return 1;
}
