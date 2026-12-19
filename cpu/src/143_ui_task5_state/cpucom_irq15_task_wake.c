/* @k10d cpucom_irq15_task_wake @ 0x10467264
 * CpucomIrq15Task: wake — set wake_flg bit 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_irq15_task_wake(int raw_self, uint32_t param_x1)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
  set_flg_obj(self->wake_flg, 0x1);
}
