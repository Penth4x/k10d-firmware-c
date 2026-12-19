/* @k10d cpucom_timeout_notify_listener @ 0x10466ffa
 * CpucomPollTimeout: notify listener via vtable slot 3 on +0x2c.
 * B-3v: original forwards caller's r5/r6 unchanged (qemu FRN_ARITY observed arity 3).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_notify_listener(void *param_1, uint32_t event, uint32_t param_3)

{
  int o = (int)(uintptr_t)param_1;
  int *listener = cpucom_timeout_get_listener(o);
  if (listener != (int *)0x0) {
    const vtbl_entry *vt = (const vtbl_entry *)(*listener);
    vt[3].fn((int)listener + (int)vt[3].adj, event, param_3);
  }
}
