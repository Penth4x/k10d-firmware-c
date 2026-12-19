/* @k10d cpucom_disp_notify_listeners @ 0x10464884
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, vtable[2], arg2 < 1)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Notifies active listeners in the 4-slot array at offset +0x48 of cls_105a7a9c.
 *   Invokes vtable slot 2 on each non-null listener. arg2 must be < 1 (single channel).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_disp_notify_listeners(int raw_self,int arg2)

{
  CpucomDispChannel *self = (CpucomDispChannel *)(void *)raw_self;
  int slot;
  
  if (arg2 < 1) {
    /* Notify each active listener via vtable slot 2 */
    for (slot = 0; slot < 4; slot++) {
      int *listener = self->listeners[slot];
      if (listener != (int *)0x0) {
        listener_notify_slot2(listener);
      }
    }
  }
}

