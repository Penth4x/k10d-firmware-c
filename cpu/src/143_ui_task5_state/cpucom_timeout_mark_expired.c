/* @k10d cpucom_timeout_mark_expired @ 0x10466fde
 * CpucomPollTimeout: set expired flag at +0x28 = 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_timeout_mark_expired(void *param_1)

{
  *(uint8_t *)((int)param_1 + 0x28) = 1;
}
