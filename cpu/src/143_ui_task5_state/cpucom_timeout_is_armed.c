/* @k10d cpucom_timeout_is_armed @ 0x10466fee
 * CpucomPollTimeout: read armed flag at +0x29.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_timeout_is_armed(void *raw_self)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;
  return self->armed;
}
