#ifndef K10D_RTOS_MSG_TASK_H
#define K10D_RTOS_MSG_TASK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

int rtos_msg_task_new(cls_105a2b50 *self);
void rtos_msg_task_delete(cls_105a2b50 *param_1,uint param_2);
int rtos_msg_task_send(int ctx, void *payload, uint32_t priority);
uint32_t rtos_msg_task_recv_poll(int param_1,uint32_t *param_2);
uint32_t rtos_msg_task_has_pending(int param_1);
void rtos_msg_task_run_loop(cls_105a2b50 *param_1);

#endif /* K10D_RTOS_MSG_TASK_H */
