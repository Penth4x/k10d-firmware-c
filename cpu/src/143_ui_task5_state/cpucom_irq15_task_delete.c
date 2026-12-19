/* @k10d cpucom_irq15_task_delete @ 0x104670ce
 * CpucomIrq15Task: dtor — destroy sub-objects, heap_free if flagged.
 * VERIFIED: stores vtable 0x105a7ea0 to *this; heap_free(this) under (flags & 1)
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_irq15_task_delete(cls_105a7ea0 *raw_self, uint flags)

{
  CpucomIrq15Task *self = (CpucomIrq15Task *)(void *)raw_self;
  if (raw_self != (cls_105a7ea0 *)0x0) {
    self->vtable = 0x105a7ea0u;
    self->cb_vtable = 0x105a7ef0u;
    self->observer_vtable = 0x105a7f08u;
    self->task_vtable = 0x105a7f28u;
    self->irq_listener_vtable = 0x105a7f40u;
    release_object_and_free_heap(self->idle_req, 2);
    cls_105a2af8_delete(self->wake_flg, 2);
    cls_1059e408_delete((cls_1059e408 *)(void *)self->irq_listener, 0);
    cls_105a2c1c_delete(self->task_obj, 0);
    reset_vtable_and_free_if_owned_10428142((cls_1059e458 *)(void *)&self->observer_vtable, 0);
    reset_vtable_and_free_if_flagged_10428182((cls_1059e478 *)(void *)&self->cb_vtable, 0);
    reset_vtable_and_free_if_flagged_10428264((cls_1059e4e0 *)(void *)&self->vtable, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
