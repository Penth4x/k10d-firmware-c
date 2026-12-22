/* ──────────────────────────────────────────────────────────────────────
 * ui_event_task.h — UiEventTask (cls_105b432c)
 * Unit 195: 4 front methods. Real typed UiEventTask *self signatures.
 * ────────────────────────────────────────────────────────────────────── */
#ifndef UI_EVENT_TASK_H
#define UI_EVENT_TASK_H

#include "structs.h"

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

/* UiEventTask (cls_105b432c) — 0x40 bytes (matches structs.h cls_105b432c). */
typedef struct UiEventTask {
  const void *vtable;         /* +0x00: base_1059e4e0 */
  uint32_t task_base[7];      /* +0x04..+0x1f: embedded base_105a2b50 / base_105a2c1c */
  uint8_t  state_byte;        /* +0x20: byte flag */
  uint8_t  active_byte;       /* +0x21: byte flag */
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

/* ── UiEventTask tail methods (typed, Units 196+197) ─────────────── */
void ui_event_task_set_active_byte(UiEventTask *self);
void ui_event_task_set_state_byte(UiEventTask *self, uint8_t val);
uint8_t ui_event_task_read_state_byte(UiEventTask *self);
void ui_event_task_clear_active_byte(UiEventTask *self);
int ui_event_task_send_request(UiEventTask *self, int target, int mode);
void ui_event_task_signal_or_wait(UiEventTask *self, int wait);
void ui_event_task_destroy_sem(UiEventTask *self);
void ui_event_task_process_event(UiEventTask *self, int evt, int param_3, int param_4);
uint32_t *ui_event_task_new(uint32_t *param_1);
void ui_event_task_delete(cls_105b432c *param_1, uint param_2);
void ui_event_task_poll_queue(UiEventTask *self);
void ui_event_task_flush_pending(UiEventTask *self);

#endif /* UI_EVENT_TASK_H */
