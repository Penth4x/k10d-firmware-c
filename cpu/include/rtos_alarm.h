#ifndef K10D_RTOS_ALARM_H
#define K10D_RTOS_ALARM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void rtos_alarm_new(cls_105a2a8c *obj);
void rtos_alarm_delete(void *param_1,uint param_2);
bool rtos_alarm_create(int *param_1);
bool rtos_alarm_start(int *count_ptr, int timeout);
bool rtos_alarm_stop(int *param_1);
void rtos_alarm_trampoline(void *param_1);

#endif /* K10D_RTOS_ALARM_H */
