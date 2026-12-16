/* @k10d set_flag_and_halt @ 0x100f1c5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: B-7 misnomer — a coprocessor command+ack handshake (sibling of set_error_flag_and_halt,
 *   different mailbox offsets/command). Writes cmd 0x80e->*0x58, 0x813->*0x5e, then waits param_1
 *   times for *0x5e & 4 (ack from the vec31 IRQ), clearing it each time, then clears *0x5e. The
 *   decompiler collapsed the ack poll into __halt() and dropped the continuation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_flag_and_halt(int ack_count)

{
  volatile unsigned short *cmd_reg    = (volatile unsigned short *)0x58;
  volatile unsigned short *status_reg = (volatile unsigned short *)0x5e;
  uint ack_iter;

  if (ack_count == 0) {
    return;
  }
  *status_reg = 0;
  *cmd_reg    = 0x80e;
  *status_reg = 0x813;
  for (ack_iter = 0; ack_iter < (uint)ack_count; ack_iter++) {
    while ((*status_reg & 4) == 0) {
      /* spin until coprocessor sets ack bit 2 in 0x5e */
    }
    *status_reg = (unsigned short)(*status_reg & 0xfffb); /* clear ack bit 2 */
  }
  *status_reg = 0;
}
