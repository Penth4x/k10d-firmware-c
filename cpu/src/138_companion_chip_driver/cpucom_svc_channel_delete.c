/* @k10d cpucom_svc_channel_delete @ 0x10461ddc
 * name: verified (ROM-verified: CPUCOM SVC channel destructor, vtable 0x105a7320)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Deleting destructor of class cls_105a7320 (CPUCOM SVC channel).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_svc_channel_delete(cls_105a7320 *raw_self, uint arg2)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;

  if (raw_self != (cls_105a7320 *)0x0) {
    /* Reset vtable pointers: 0x105a7320 (vtable), 0x105a73b0 (secondary vtable) */
    self->vtable = 0x105a7320u;
    self->reply_vtable = 0x105a73b0u;
    /* Destroy base class (cls_105a7bf0) */
    cls_105a7bf0_delete((cls_105a7bf0 *)raw_self, 0);
    if ((arg2 & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
  return;
}
