/* @k10d cpucom_timeout_notify_listener @ 0x10466ffa
 * CpucomPollTimeout: notify listener via vtable slot 3 on +0x2c.
 * B-3v: original forwards caller's r5/r6 unchanged (qemu FRN_ARITY observed arity 3).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_notify_listener(void *raw_self, uint32_t event, uint32_t arg3)

{
  CpucomPollTimeout *self = (CpucomPollTimeout *)(void *)raw_self;

  int *listener = self->listener;
  if (listener != (int *)0x0) {
    const vtbl_entry *vt = (const vtbl_entry *)(*listener);
    vt[3].fn((int)listener + (int)vt[3].adj, event, arg3);
  }
}
