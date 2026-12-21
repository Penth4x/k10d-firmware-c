/* ---------------------------------------------------------------------------
 * cpucom_irq15_task.c — CpucomIrq15Task class (vtable 0x105a7ea0, Task 5, 11 methods)
 *
 * Methods (in ROM address order):
 *   cpucom_irq15_task_new               @ 0x1046701a
 *   cpucom_irq15_task_delete            @ 0x104670ce
 *   cpucom_irq15_task_init              @ 0x10467180
 *   cpucom_irq15_task_register_irq      @ 0x104671e6
 *   cpucom_irq15_task_noop_stub         @ 0x1046720e
 *   cpucom_poll_on_irq15                @ 0x10467210
 *   cpucom_irq15_on_status_dirty_event  @ 0x10467238
 *   cpucom_irq15_stub_true_a            @ 0x1046725c
 *   cpucom_irq15_stub_true_b            @ 0x10467260
 *   cpucom_irq15_task_wake              @ 0x10467264
 *   ui_task5_body                       @ 0x1046727a
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "irq_dispatcher.h"
#include "rtos_task.h"
#include "cpucom_task6.h"
#include "cpucom_spi_driver.h"
#include "cpucom_msg.h"
#include "cpucom_irq15_task.h"
#include "cpucom_status_ctx.h"

/* @k10d cpucom_irq15_task_new @ 0x1046701a
 * name: verified (ctor: heap_alloc(0x54) when NULL, stores vtables, inits sub-objects)
 * unit: 143_ui_task5_state
 * @end */
CpucomIrq15Task *cpucom_irq15_task_new(CpucomIrq15Task *self)
{
  if (self != NULL || (self = (CpucomIrq15Task *)heap_alloc((void *)0x54), self != NULL)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(&self->vtable));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(&self->cb_vtable));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(void *)&self->observer_vtable));
    rtos_task_new((RtosTask *)(void *)self->task_obj);
    irq_source_slot_new((IrqSourceSlot *)(void *)self->irq_listener);
    self->vtable = 0x105a7ea0u;
    self->cb_vtable = 0x105a7ef0u;
    self->observer_vtable = 0x105a7f08u;
    self->task_vtable = 0x105a7f28u;
    self->irq_listener_vtable = 0x105a7f40u;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(void *)self->wake_flg));
    self->status_ctx = NULL;
    self->irq_drv = NULL;
    self->transport = NULL;
    cpucom_msg_new((CpucomMsg *)(uintptr_t)((char *)self->idle_req), 0);
  }
  return self;
}

/* @k10d cpucom_irq15_task_delete @ 0x104670ce
 * name: verified (dtor: resets vtables, destroys sub-objects, heap_free if flags & 1)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_irq15_task_delete(CpucomIrq15Task *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7ea0u;
    self->cb_vtable = 0x105a7ef0u;
    self->observer_vtable = 0x105a7f08u;
    self->task_vtable = 0x105a7f28u;
    self->irq_listener_vtable = 0x105a7f40u;
    cpucom_msg_delete((CpucomMsg *)(uintptr_t)(self->idle_req), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(self->wake_flg), 2);
    irq_source_slot_delete((IrqSourceSlot *)(void *)self->irq_listener, 0);
    rtos_task_delete((RtosTask *)(self->task_obj), 0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(void *)&self->observer_vtable), 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)(void *)&self->cb_vtable), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)(void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_irq15_task_init @ 0x10467180
 * name: verified (init: wait wake_flg, alloc pool + task, set cmd/insize, store cb)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_irq15_task_init(CpucomIrq15Task *self)
{
  void *msg;

  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)self->wake_flg), 0);
  rtos_task_alloc_and_create((RtosTask *)self->task_obj, 7, 0x800, 4);
  msg = (void *)self->idle_req;
  cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(msg), 0);
  cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(msg), 0);
  cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(msg), (void *)(uintptr_t)((char *)&self->cb_vtable));
  cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(msg), 0);
  return 1;
}

/* @k10d cpucom_irq15_task_register_irq @ 0x104671e6
 * name: verified (register IRQ listener via vtable slot 3 on +0x34 irq_drv)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_irq15_task_register_irq(CpucomIrq15Task *self)
{
  uintptr_t subobj = (uintptr_t)self->irq_drv + 4;
  const vtbl_entry *vt = *(const vtbl_entry *const *)subobj;

  vt[3].fn((int)subobj + (int)vt[3].adj, (int)(uintptr_t)self->irq_listener, 0);
  return 1;
}

/* @k10d cpucom_irq15_task_noop_stub @ 0x1046720e
 * name: by shape (2-byte bare ret)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_irq15_task_noop_stub(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d cpucom_poll_on_irq15 @ 0x10467210
 * name: verified (poll on IRQ15: if line asserted, wake task)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_poll_on_irq15(CpucomIrq15Task *self, int irq_num)
{
  if (irq_num == 0xf && cpucom_request_line_asserted((CpucomSpiDriver *)(uintptr_t)((int)(uintptr_t)self->irq_drv)) != 0) {
    cpucom_irq15_task_wake(self, 0);
  }
  return 0;
}

/* @k10d cpucom_irq15_on_status_dirty_event @ 0x10467238
 * name: verified (on event 0x1090001: set flag at status_ctx+0x60 if is_dirty non-zero)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_irq15_on_status_dirty_event(CpucomIrq15Task *self, int event_id, int is_dirty)
{
  if (event_id == 0x1090001 && is_dirty != 0) {
    cpucom_status_ctx_set_dirty((CpucomStatusCtx *)(uintptr_t)((char *)self->status_ctx), 1);
  }
  return 0;
}

/* @k10d cpucom_irq15_stub_true_a @ 0x1046725c
 * name: by shape (4-byte return 1 stub)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_irq15_stub_true_a(void)
{
  return 1;
}

/* @k10d cpucom_irq15_stub_true_b @ 0x10467260
 * name: by shape (4-byte return 1 stub)
 * unit: 143_ui_task5_state
 * @end */
uint32_t cpucom_irq15_stub_true_b(void)
{
  return 1;
}

/* @k10d cpucom_irq15_task_wake @ 0x10467264
 * name: verified (wake: set wake_flg bit 0)
 * unit: 143_ui_task5_state
 * @end */
void cpucom_irq15_task_wake(CpucomIrq15Task *self, uint32_t unused)
{
  (void)unused;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->wake_flg), 0x1);
}

/* @k10d ui_task5_body @ 0x1046727a
 * name: verified (Task 5 infinite loop: wait/clear wake_flg, resubmit dirty status_ctx or repost idle_req)
 * unit: 143_ui_task5_state
 * @end */
void ui_task5_body(CpucomIrq15Task *self)
{
  do {
    while (true) {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)(self->wake_flg), 1, (uint32_t *)(void *)(NULL), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)(self->wake_flg), 1);
      if (((CpucomStatusCtx *)self->status_ctx)->dirty_flag == '\0') {
        break;
      }
      cpucom_ctx_resubmit((CpucomStatusCtx *)self->status_ctx, (char *)&self->cb_vtable);
    }
    cpucom_repost_request((CpucomTask6 *)(uintptr_t)(self->transport), (CpucomMsg *)(uintptr_t)(self->idle_req));
  } while (true);
}
