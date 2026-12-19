/* @k10d cpucom_timeout_is_expired @ 0x10466fd8
 * CpucomPollTimeout: read expired flag at +0x28.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_timeout_is_expired(uint8_t *raw_self)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;
  return self->expired;
}
