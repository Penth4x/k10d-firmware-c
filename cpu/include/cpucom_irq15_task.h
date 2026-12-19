/* ---------------------------------------------------------------------------
 * cpucom_irq15_task.h — CpucomIrq15Task class (vtable 0x105a7ea0, Task 5, 11 methods)
 *
 * RTOS Task 5 driving companion CPUCOM IRQ15 line polling and Cmd 0x01
 * status-ctx resubmission (Unit 143).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_IRQ15_TASK_H
#define CPUCOM_IRQ15_TASK_H

#include "cpucom_channel.h"

/* CpucomIrq15Task (cls_105a7ea0, Unit 143) — sizeof == 0x60 (ctor heap_allocs 0x54) */
typedef struct CpucomIrq15Task {
  uint32_t vtable;                          /* +0x00 */
  uint32_t cb_vtable;                       /* +0x04 (cb_subobj at &self->cb_vtable) */
  uint32_t observer_vtable;                 /* +0x08 */
  uint8_t  task_obj[0x10];                  /* +0x0c..+0x1b */
  uint32_t task_vtable;                     /* +0x1c */
  union {                                   /* +0x20..+0x27 */
    uint32_t irq_listener_vtable;
    int      irq_listener[2];
  };
  uint32_t wake_flg[2];                     /* +0x28..+0x2f */
  void    *status_ctx;                      /* +0x30 */
  int     *irq_drv;                         /* +0x34 */
  void    *transport;                       /* +0x38 */
  uint8_t  idle_req[0x24];                  /* +0x3c..+0x5f */
} CpucomIrq15Task;

typedef char _irq15_size_check[(sizeof(CpucomIrq15Task) == 0x60) ? 1 : -1];
typedef char _irq15_off_vtable_check[(offsetof(CpucomIrq15Task, vtable) == 0x00) ? 1 : -1];
typedef char _irq15_off_cb_vtable_check[(offsetof(CpucomIrq15Task, cb_vtable) == 0x04) ? 1 : -1];
typedef char _irq15_off_observer_vtable_check[(offsetof(CpucomIrq15Task, observer_vtable) == 0x08) ? 1 : -1];
typedef char _irq15_off_task_obj_check[(offsetof(CpucomIrq15Task, task_obj) == 0x0c) ? 1 : -1];
typedef char _irq15_off_task_vtable_check[(offsetof(CpucomIrq15Task, task_vtable) == 0x1c) ? 1 : -1];
typedef char _irq15_off_irq_listener_check[(offsetof(CpucomIrq15Task, irq_listener) == 0x20) ? 1 : -1];
typedef char _irq15_off_wake_flg_check[(offsetof(CpucomIrq15Task, wake_flg) == 0x28) ? 1 : -1];
typedef char _irq15_off_status_ctx_check[(offsetof(CpucomIrq15Task, status_ctx) == 0x30) ? 1 : -1];
typedef char _irq15_off_irq_drv_check[(offsetof(CpucomIrq15Task, irq_drv) == 0x34) ? 1 : -1];
typedef char _irq15_off_transport_check[(offsetof(CpucomIrq15Task, transport) == 0x38) ? 1 : -1];
typedef char _irq15_off_idle_req_check[(offsetof(CpucomIrq15Task, idle_req) == 0x3c) ? 1 : -1];

CpucomIrq15Task *cpucom_irq15_task_new(CpucomIrq15Task *self);
void             cpucom_irq15_task_delete(CpucomIrq15Task *self, uint flags);
uint32_t         cpucom_irq15_task_init(CpucomIrq15Task *self);
uint32_t         cpucom_irq15_task_register_irq(CpucomIrq15Task *self);
uint32_t         cpucom_irq15_task_noop_stub(uint32_t val);
uint32_t         cpucom_poll_on_irq15(CpucomIrq15Task *self, int irq_num);
uint32_t         cpucom_irq15_on_status_dirty_event(CpucomIrq15Task *self, int event_id, int is_dirty);
uint32_t         cpucom_irq15_stub_true_a(void);
uint32_t         cpucom_irq15_stub_true_b(void);
void             cpucom_irq15_task_wake(CpucomIrq15Task *self, uint32_t unused);
void             ui_task5_body(CpucomIrq15Task *self);

#endif /* CPUCOM_IRQ15_TASK_H */
