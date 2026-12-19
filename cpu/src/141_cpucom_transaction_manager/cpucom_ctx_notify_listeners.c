/* @k10d cpucom_ctx_notify_listeners @ 0x104645e4
 * name: verified (ROM-verified: notifies listeners[ch][0..3] at +0x50 with evt 0x0c0001; resubmits if none active)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Notifies active listeners in the 4-slot array at offset +0x50 of the CPUCOM Cmd 0x01
 *   status context. Invokes vtable slot 2 (is_active) then slot 3 (on_event with evt 0x0c0001)
 *   on each non-null listener. If no listener is active, resubmits the status poll.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_ctx_notify_listeners(int *param_1,int param_2,uint32_t param_3)

{
  bool any_active = false;
  int slot;
  
  /* Notify each active listener: check slot 2 (is_active), then invoke slot 3 (on_event) */
  for (slot = 0; slot < 4; slot++) {
    int *listener = cpucom_status_get_listener((int)param_1, param_2, slot);
    if (listener != (int *)0x0 && listener_is_active(listener)) {
      listener_on_event(listener, 0x0c0001, param_3);
      any_active = true;
    }
  }
  /* If no listener was active, resubmit the status poll */
  if (!any_active) {
    cpucom_ctx_resubmit(param_1, cpucom_get_reply_ctx((int)param_1));
  }
}

