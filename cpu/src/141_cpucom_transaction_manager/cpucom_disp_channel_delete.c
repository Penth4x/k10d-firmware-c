/* @k10d cpucom_disp_channel_delete @ 0x10464798
 * name: verified (ROM-verified: CPUCOM DISP channel destructor, vtable 0x105a7a9c)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Deleting destructor of class cls_105a7a9c (Display/Control CPUCOM channel).
 *   Resets the vtable, destroys base members, frees the object when (arg2 & 1).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_disp_channel_delete(cls_105a7a9c *raw_self, uint arg2)

{
  CpucomDispChannel *self = (CpucomDispChannel *)(void *)raw_self;
  if (raw_self != (cls_105a7a9c *)0x0) {
    self->vtable = 0x105a7a9cu;
    self->sub_vtable = 0x105a7b2cu;
    cls_105a7bf0_delete((cls_105a7bf0 *)raw_self, 0);
    if ((arg2 & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
  return;
}
