/* @k10d cpucom_irq15_task_new @ 0x1046701a
 * CpucomIrq15Task: ctor — heap_alloc(0x54), store vtable, init sub-objects.
 * VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105a7ea0; returns raw_self
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t * cpucom_irq15_task_new(uint32_t *raw_self)

{
  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)0x54), raw_self != (uint32_t *)0x0)) {
    CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
    cls_1059e4e0_new(&self->vtable);
    cls_1059e478_new(&self->cb_vtable);
    cls_1059e458_new((cls_1059e458 *)(void *)&self->observer_vtable);
    cls_105a2c1c_new((cls_105a2c1c *)(void *)self->task_obj);
    cls_1059e408_new((cls_1059e408 *)(void *)self->irq_listener);
    self->vtable = 0x105a7ea0u;
    self->cb_vtable = 0x105a7ef0u;
    self->observer_vtable = 0x105a7f08u;
    self->task_vtable = 0x105a7f28u;
    self->irq_listener_vtable = 0x105a7f40u;
    cls_105a2af8_new((cls_105a2af8 *)(void *)self->wake_flg);
    self->status_ctx = (void *)0x0;
    self->irq_drv = (int *)0x0;
    self->transport = (void *)0x0;
    cpucom_request_clone((char *)self->idle_req, 0);
  }
  return raw_self;
}
