/* @k10d cpucom_timeout_on_expire @ 0x10466f6e
 * CpucomPollTimeout: on timer expiry — mark expired + notify listener with event 0x40002.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

/* WARNING: Struct "cls_105a7df8": ignoring multiple overlapping fields */

void cpucom_timeout_on_expire(cls_105a7df8 *raw_self)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;

  self->expired = 1;
  /* B-3v: original loads r5=0x40002 (the forwarded event) before this call (asm 0x10466f7c). */
  cpucom_timeout_notify_listener(raw_self, 0x40002, 0);
}
