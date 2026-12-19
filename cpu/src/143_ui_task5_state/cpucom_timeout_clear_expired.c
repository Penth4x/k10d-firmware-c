/* @k10d cpucom_timeout_clear_expired @ 0x10466fe6
 * CpucomPollTimeout: clear expired flag at +0x28 = 0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_clear_expired(void *obj)

{
  cpucom_timeout_write_expired((int)(uintptr_t)obj, 0);
}
