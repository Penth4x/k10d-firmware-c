/* @k10d cpucom_timeout_mark_expired @ 0x10466fde
 * CpucomPollTimeout: set expired flag at +0x28 = 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_mark_expired(void *raw_self)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;
  self->expired = 1;
}
