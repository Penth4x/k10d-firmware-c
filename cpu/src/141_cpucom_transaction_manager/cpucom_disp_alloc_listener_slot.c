/* @k10d cpucom_disp_alloc_listener_slot @ 0x10464850
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, arg2 < 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Allocates a listener slot in the 4-slot array at offset +0x48 of cls_105a7a9c.
 *   arg2 must be < 1 (single channel). Returns 1 on success, 0 if no free slot.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_disp_alloc_listener_slot(void *raw_self,int arg2,uint32_t arg3)

{
  CpucomDispChannel *self = (CpucomDispChannel *)(void *)raw_self;
  int slot;
  
  if (arg2 < 1) {
    /* Find first free listener slot */
    for (slot = 0; slot < 4; slot++) {
      if (self->listeners[slot] == (int *)0x0) {
        self->listeners[slot] = (int *)arg3;
        return 1;
      }
    }
  }
  return 0;
}

