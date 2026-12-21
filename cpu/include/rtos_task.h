/* ---------------------------------------------------------------------------
 * rtos_task.h — RtosTask class (vtable 0x105a2c1c, 0x14 bytes, 6 methods)
 *
 * REALOS / uITRON task C++ wrapper (acre_tsk / cre_tsk / sta_tsk / ext_tsk).
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_TASK_H
#define K10D_RTOS_TASK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct RtosTask {
  int32_t   task_id;    /* +0x00: REALOS task ID (from acre_tsk/cre_tsk) */
  int32_t   priority;   /* +0x04: task initial priority */
  uint32_t *stack_base; /* +0x08: stack base (0x5aa55aa5 canary at *stack_base) */
  int32_t   stack_size; /* +0x0c: stack size in bytes */
  uint32_t  vtable;     /* +0x10: vtable pointer (DAT_105a2c1c) */
} RtosTask;
_Static_assert(sizeof(RtosTask) == 0x14, "RtosTask size");
_Static_assert(offsetof(RtosTask, task_id) == 0x00, "RtosTask.task_id");
_Static_assert(offsetof(RtosTask, priority) == 0x04, "RtosTask.priority");
_Static_assert(offsetof(RtosTask, stack_base) == 0x08, "RtosTask.stack_base");
_Static_assert(offsetof(RtosTask, stack_size) == 0x0c, "RtosTask.stack_size");
_Static_assert(offsetof(RtosTask, vtable) == 0x10, "RtosTask.vtable");

void rtos_task_new(RtosTask *self);
void rtos_task_delete(RtosTask *self, uint flags);
int  rtos_task_alloc_and_create(RtosTask *self, int priority, int stack_size, int pool_idx);
bool rtos_task_start(RtosTask *self);
void rtos_task_entry_trampoline(RtosTask *self);
int  rtos_task_create(RtosTask *self, int task_id, int priority, uint32_t *stack_base, int stack_size);

#endif /* K10D_RTOS_TASK_H */
