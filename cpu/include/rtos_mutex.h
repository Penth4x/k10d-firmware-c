/* ---------------------------------------------------------------------------
 * rtos_mutex.h — RtosMutex class (vtable 0x105a2be0, 0x8 bytes, 6 methods)
 *
 * REALOS / uITRON mutex C++ wrapper (acre_mtx / cre_mtx / tloc_mtx / unl_mtx).
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_MUTEX_H
#define K10D_RTOS_MUTEX_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct RtosMutex {
    int32_t  mtx_id; /* +0x00: REALOS mutex ID */
    uint32_t vtable; /* +0x04: vtable pointer (DAT_105a2be0) */
} RtosMutex;
_Static_assert(sizeof(RtosMutex) == 0x8, "RtosMutex size");
_Static_assert(offsetof(RtosMutex, mtx_id) == 0x0, "RtosMutex.mtx_id");
_Static_assert(offsetof(RtosMutex, vtable) == 0x4, "RtosMutex.vtable");

void     rtos_mutex_new(RtosMutex *self);
void     rtos_mutex_delete(RtosMutex *self, uint32_t flags);
uint32_t rtos_mutex_create_auto(RtosMutex *self, uint32_t attr_type, uint32_t ceil_pri);
void     rtos_mutex_lock(RtosMutex *self);
bool     rtos_mutex_unlock(RtosMutex *self);
int      rtos_mutex_create(RtosMutex *self, int mtx_id, int attr_type, uint16_t ceil_pri);

#endif /* K10D_RTOS_MUTEX_H */
