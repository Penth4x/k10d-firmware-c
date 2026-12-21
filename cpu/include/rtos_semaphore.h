/* ---------------------------------------------------------------------------
 * rtos_semaphore.h — RtosSemaphore class (vtable 0x105a2bf8, 0x8 bytes, 7 methods)
 *
 * REALOS / uITRON semaphore C++ wrapper (acre_sem / cre_sem / sig_sem / twai_sem / ref_sem).
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_SEMAPHORE_H
#define K10D_RTOS_SEMAPHORE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct RtosSemaphore {
    int32_t  sem_id; /* +0x00: REALOS semaphore ID */
    uint32_t vtable; /* +0x04: vtable pointer (DAT_105a2bf8) */
} RtosSemaphore;
_Static_assert(sizeof(RtosSemaphore) == 0x8, "RtosSemaphore size");
_Static_assert(offsetof(RtosSemaphore, sem_id) == 0x0, "RtosSemaphore.sem_id");
_Static_assert(offsetof(RtosSemaphore, vtable) == 0x4, "RtosSemaphore.vtable");

void     rtos_semaphore_new(RtosSemaphore *self);
void     rtos_semaphore_delete(RtosSemaphore *self, uint32_t flags);
void     rtos_semaphore_create_auto(RtosSemaphore *self, uint32_t init_cnt, uint32_t max_cnt);
bool     rtos_semaphore_signal(RtosSemaphore *self);
bool     rtos_semaphore_wait_timed(RtosSemaphore *self, int timeout);
uint32_t rtos_semaphore_query_count(RtosSemaphore *self);
int      rtos_semaphore_create(RtosSemaphore *self, int sem_id, uint32_t init_cnt, uint32_t max_cnt);

#endif /* K10D_RTOS_SEMAPHORE_H */
