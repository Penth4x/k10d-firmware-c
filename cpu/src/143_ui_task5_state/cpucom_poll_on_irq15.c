/* @k10d cpucom_poll_on_irq15 @ 0x10467210
 * CpucomIrq15Task: poll on IRQ15 — if line asserted, wake task.
 * VERIFIED: d313: vtable 0x105a7ea0 IRQ interface; raised between transfers it is ignored
 * (branch at 0x10467228 taken 4/4)
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_poll_on_irq15(int raw_self, int arg2)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
  int val1;

  if ((arg2 == 0xf) && (val1 = cpucom_request_line_asserted((int)(uintptr_t)self->irq_drv), val1 != 0)) {
    cpucom_irq15_task_wake(raw_self, 0);
  }
  return 0;
}
