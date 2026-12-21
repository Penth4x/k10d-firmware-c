/* ---------------------------------------------------------------------------
 * rtos_msg_task.h — RtosMsgTask class (vtable 0x105a2b50, 0x1c bytes, 6 methods)
 *
 * REALOS message-driven task deriving from RtosTask (+0x00..+0x13) and
 * embedding an RtosMailbox (+0x14..+0x1b) with generic message wait-loop.
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_MSG_TASK_H
#define K10D_RTOS_MSG_TASK_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "rtos_task.h"
#include "rtos_mailbox.h"

typedef struct RtosMsgTask {
  RtosTask    task;    /* +0x00..+0x13: RTOS task base (vtable @ +0x10 = DAT_105a2b50) */
  RtosMailbox mailbox; /* +0x14..+0x1b: embedded request mailbox */
} RtosMsgTask;
_Static_assert(sizeof(RtosMsgTask) == 0x1c, "RtosMsgTask size");
_Static_assert(offsetof(RtosMsgTask, task) == 0x00, "RtosMsgTask.task");
_Static_assert(offsetof(RtosMsgTask, mailbox) == 0x14, "RtosMsgTask.mailbox");

RtosMsgTask *rtos_msg_task_new(RtosMsgTask *self);
void         rtos_msg_task_delete(RtosMsgTask *self, uint flags);
int          rtos_msg_task_send(RtosMsgTask *self, void *payload, uint32_t priority);
uint32_t     rtos_msg_task_recv_poll(RtosMsgTask *self, uint32_t *out_payload);
uint32_t     rtos_msg_task_has_pending(RtosMsgTask *self);
void         rtos_msg_task_run_loop(RtosMsgTask *self);

#endif /* K10D_RTOS_MSG_TASK_H */
