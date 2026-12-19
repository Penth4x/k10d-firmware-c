/* @k10d cpucom_timeout_set_armed @ 0x10466ff4
 * CpucomPollTimeout: set armed flag at +0x29.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_set_armed(uint8_t *raw_self, uint8_t value)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;
  self->armed = value;
}
