#ifndef K10D_RTOS_TASK_H
#define K10D_RTOS_TASK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void rtos_task_new(cls_105a2c1c *obj);
void rtos_task_delete(void *param_1,uint param_2);
int rtos_task_alloc_and_create(cls_105a2c1c *task_ctrl, int task_id, int pool_idx, int stack_size);
bool rtos_task_start(cls_105a2c1c *task_obj);
void rtos_task_entry_trampoline(int param_1);
int rtos_task_create(int *msg_box, int task_id, int priority, uint32_t *magic_out, int stack_size);

#endif /* K10D_RTOS_TASK_H */
