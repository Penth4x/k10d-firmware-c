#ifndef K10D_RTOS_HEAP_POOL_H
#define K10D_RTOS_HEAP_POOL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void * get_system_heap(void);
uint32_t mempool_get_block(uint8_t *heap_desc, void *alloc_size, int pool_idx);
uint32_t mempool_release_block(void *pool_desc, void *block_ptr);
int rtos_heap_pool_new(void *heap_desc);
void rtos_heap_pool_delete(int param_1,uint param_2);
void rtos_heap_pool_init_slots(void *param_1);

#endif /* K10D_RTOS_HEAP_POOL_H */
