/* @k10d cpucom_timeout_stop @ 0x10466fb4
 * CpucomPollTimeout: stop — if armed, release timer + disarm.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_stop(void *raw_self)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;

  if (self->armed != '\0') {
    check_kernel_object_id_valid((int *)self->timer_obj);
    self->armed = 0;
  }
}
