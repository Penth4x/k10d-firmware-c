/* @k10d infinite_loop_100f1cb0 @ 0x100f1cb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: B-7 misnomer — a coprocessor command+single-ack handshake. Writes cmd 0x672->*0x58,
 *   0x213->*0x5e, waits once for *0x5e & 4 (ack from the vec31 IRQ), then clears *0x5e. The
 *   decompiler collapsed the ack poll into __halt() and dropped the continuation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void infinite_loop_100f1cb0(void)

{
  volatile unsigned short *coproc_cmd_reg = (volatile unsigned short *)0x58;
  volatile unsigned short *coproc_status_reg = (volatile unsigned short *)0x5e;

  *coproc_status_reg = 0;
  *coproc_cmd_reg = 0x672;
  *coproc_status_reg = 0x213;
  while ((*coproc_status_reg & 4) == 0) {
    /* wait for coprocessor ack (bit 2 of 0x5e) */
  }
  *coproc_status_reg = 0;
}
