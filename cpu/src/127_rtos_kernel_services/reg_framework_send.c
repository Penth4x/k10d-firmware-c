/* @k10d reg_framework_send @ 0x10459abe
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed rtos_mailbox_init_default)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sends a message to the mailbox whose id is stored at param_1+0x14 via rtos_mailbox_send.
 * summary:
 *   One-call wrapper in the rtos_wrappers_and_heap module that forwards r5/r6 as the
 *   payload/code to rtos_mailbox_send, targeting the mailbox id at offset 0x14 of the object
 *   in param_1. Returns the kernel send status. No camera-specific role is evident from the
 *   code or callees.
 * B-3 FIX (d327): original bytes (verified static decode of 0x10459abe) only remap r4 ->
 *   param_1+0x14; r5 and r6 are passed THROUGH unchanged to rtos_mailbox_send. The decompile
 *   dropped them (r5_in/r6_in read as uninitialised locals), and every caller was emitted with
 *   a single argument, so the payload+code never reached the mailbox. Restore the two forwarded
 *   params; callers must be fixed to pass the built packet (r5) and code (r6).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mailbox.h"

/* Register-framework enqueue (internal command bus; interval engine + AE writers use it).
   payload -> r5 (message payload), priority -> r6 (message code). */

int reg_framework_send(int ctx, void *payload, uint32_t priority)

{
  return rtos_mailbox_send((RtosMailbox *)(ctx + 0x14), payload, priority);
}
