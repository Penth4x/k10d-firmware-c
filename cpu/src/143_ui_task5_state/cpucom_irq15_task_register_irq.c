/* @k10d cpucom_irq15_task_register_irq @ 0x104671e6
 * CpucomIrq15Task: register IRQ listener via vtable slot 3 on +0x34 irq_drv.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_irq15_task_register_irq(void *raw_self)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;

  uintptr_t subobj = (uintptr_t)self->irq_drv + 4;
  const vtbl_entry *vt = *(const vtbl_entry *const *)subobj;
  vt[3].fn((int)subobj + (int)vt[3].adj, (int)(uintptr_t)self->irq_listener, 0);
  return 1;
}
