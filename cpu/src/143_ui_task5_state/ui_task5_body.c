/* @k10d ui_task5_body @ 0x1046727a
 * CpucomIrq15Task: Task 5 body — infinite loop: wait/clear wake_flg, resubmit or repost.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ui_task5_body(int raw_self)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
  do {
    while( true ) {
      eventflag_wai_flg(self->wake_flg, 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->wake_flg, 1);
      if (((CpucomStatusCtx *)self->status_ctx)->dirty_flag == '\0') break;
      cpucom_ctx_resubmit((int *)self->status_ctx, (char *)&self->cb_vtable);
    }
    cpucom_repost_request(self->transport, self->idle_req);
  } while( true );
}
