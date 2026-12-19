/* @k10d ui_task5_body @ 0x1046727a
 * CpucomIrq15Task: Task 5 body — infinite loop: wait/clear wake_flg, resubmit or repost.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ui_task5_body(int param_1)

{
  do {
    while( true ) {
      eventflag_wai_flg(cpucom_irq15_get_wake_flg(param_1), 1, (uint32_t *)0x0, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(cpucom_irq15_get_wake_flg(param_1), 1);
      if (cpucom_status_get_dirty((int)(uintptr_t)cpucom_irq15_get_status_ctx(param_1)) == '\0') break;
      cpucom_ctx_resubmit((int *)cpucom_irq15_get_status_ctx(param_1), (char *)cpucom_irq15_get_cb_subobj(param_1));
    }
    cpucom_repost_request(cpucom_irq15_get_transport(param_1), cpucom_irq15_get_idle_req(param_1));
  } while( true );
}
