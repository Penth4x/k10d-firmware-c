/* @k10d cpucom_irq15_task_wake @ 0x10467264
 * CpucomIrq15Task: wake — set wake_flg bit 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_irq15_task_wake(int param_1, uint32_t param_x1)

{
  set_flg_obj(cpucom_irq15_get_wake_flg(param_1), 0x1);
}
