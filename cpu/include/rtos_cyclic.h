#ifndef K10D_RTOS_CYCLIC_H
#define K10D_RTOS_CYCLIC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void rtos_cyclic_new(cls_105a2ab0 *obj);
int * rtos_cyclic_new_with_period(int *param_1,int param_2);
void rtos_cyclic_delete(void *param_1,uint param_2);
int rtos_cyclic_create(int *param_1,int param_2);
bool rtos_cyclic_start(int *param_1,int param_2);
bool rtos_cyclic_stop(int *param_1);
void rtos_cyclic_trampoline(int param_1);

#endif /* K10D_RTOS_CYCLIC_H */
