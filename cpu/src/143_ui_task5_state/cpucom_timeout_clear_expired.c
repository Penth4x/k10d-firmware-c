/* @k10d cpucom_timeout_clear_expired @ 0x10466fe6
 * CpucomPollTimeout: clear expired flag at +0x28 = 0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_timeout_clear_expired(void *obj)

{
  uint8_t *flag_byte = (uint8_t *)((int)obj + 0x28);
  *flag_byte = 0;
}
