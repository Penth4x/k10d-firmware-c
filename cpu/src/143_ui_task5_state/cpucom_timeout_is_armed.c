/* @k10d cpucom_timeout_is_armed @ 0x10466fee
 * CpucomPollTimeout: read armed flag at +0x29.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t cpucom_timeout_is_armed(void *param_1)

{
  return *(uint8_t *)((int)param_1 + 0x29);
}
