/* @k10d set_error_flag_and_halt @ 0x100f0a1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: the "halt" name is a decompiler misnomer. This issues a command via the low-memory
 *   coprocessor mailbox (0x48/0x4e) and waits for param_1 hardware acks (bit 2 of 0x4e, raised
 *   by the vec31 coprocessor IRQ), clearing the ack each time, then clears the mailbox. The
 *   decompiler collapsed the ack poll-wait into __halt() and dropped the continuation
 *   ("Removing unreachable block (ram,0x100f0a58)"), which hangs the recompile forever.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_error_flag_and_halt(int ack_count)

{
  volatile unsigned short *mailbox_reg = (volatile unsigned short *)0x48;
  volatile unsigned short *status_reg  = (volatile unsigned short *)0x4e;
  int ack_idx;

  if (ack_count == 0) {
    return;
  }
  *status_reg  = 0;
  *mailbox_reg = 0x80d;
  *status_reg  = 0x813;
  /* ack_count < 0 falls straight through to the final clear (the loop body never runs). */
  for (ack_idx = 0; ack_idx < ack_count; ack_idx++) {
    while ((*status_reg & 4) == 0) {
      /* spin until the coprocessor sets the ack bit (vec31 IRQ handler) */
    }
    *status_reg = (unsigned short)(*status_reg & 0xfffb);  /* consume the ack */
  }
  *status_reg = 0;
}
