/* @k10d cpucom_ctx_mark_reply_done @ 0x10464698
 * name: verified (ROM-verified: signals eventflag +0x34 bit 2)
 * unit: 141_cpucom_transaction_manager (CPUCOM Transaction Manager)
 * purpose:
 *   Signals event flag bit 2 at offset +0x34 of the CPUCOM Cmd 0x01 status context.
 *   Indicates the reply has been processed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_ctx_mark_reply_done(int raw_self)

{
  CpucomStatusCtx *self = (CpucomStatusCtx *)(void *)raw_self;
  set_flg_obj(self->event_flg, 0x2);
  return 0;
}

