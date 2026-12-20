/* ──────────────────────────────────────────────────────────────────────
 * ui_event_task.h — UiEventTask (cls_105b432c)
 * Unit 195: 4 front methods. Real typed UiEventTask *self signatures.
 * ────────────────────────────────────────────────────────────────────── */
#ifndef UI_EVENT_TASK_H
#define UI_EVENT_TASK_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

/* UiEventTask (cls_105b432c) — 0x40 bytes (matches structs.h cls_105b432c). */
typedef struct UiEventTask {
  const void *vtable;         /* +0x00: base_1059e4e0 */
  uint32_t task_base[7];      /* +0x04..+0x1f: embedded base_105a2b50 / base_105a2c1c */
  uint8_t  state_byte;        /* +0x20: byte flag */
  uint8_t  pending_flag;      /* +0x21: byte flag */
  uint8_t  pad_22[2];         /* +0x22..+0x23 */
  uint32_t evflag[2];         /* +0x24..+0x2b: embedded eventflag */
  uint32_t sem_a[2];          /* +0x2c..+0x33: embedded semaphore A */
  uint32_t sem_b[2];          /* +0x34..+0x3b: embedded semaphore B */
  uint32_t field_0x3c;        /* +0x3c */
} UiEventTask;

_Static_assert(offsetof(UiEventTask, task_base) == 0x04, "UiEventTask.task_base");
_Static_assert(offsetof(UiEventTask, evflag)    == 0x24, "UiEventTask.evflag");
_Static_assert(offsetof(UiEventTask, sem_a)     == 0x2c, "UiEventTask.sem_a");
_Static_assert(offsetof(UiEventTask, sem_b)     == 0x34, "UiEventTask.sem_b");
_Static_assert(sizeof(UiEventTask)              == 0x40, "UiEventTask must be 0x40 bytes");

/* ── UiEventTask front methods (typed) ───────────────────────────── */
uint32_t ui_event_task_get_instance(void);
uint32_t ui_event_task_init_fields(UiEventTask *self);
uint32_t ui_event_task_stub_true(void);
uint32_t ui_event_task_stub_ret(uint32_t param_1);

#endif /* UI_EVENT_TASK_H */
