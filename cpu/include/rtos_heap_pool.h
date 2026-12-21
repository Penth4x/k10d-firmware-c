/* ---------------------------------------------------------------------------
 * rtos_heap_pool.h — RtosHeapPool class (0x90 bytes, 6 methods)
 *
 * REALOS 7-pool memory pool table (7 x 0x14-byte RtosMemPoolSlot + count).
 * Global system heap singleton lives at SDRAM 0x8002eff8.
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_HEAP_POOL_H
#define K10D_RTOS_HEAP_POOL_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct RtosMemPoolSlot {
  uint8_t  in_use;    /* +0x00: 1 if pool created, 0 otherwise */
  uint8_t  flags;     /* +0x01 */
  uint8_t  pad_02[2]; /* +0x02..+0x03 */
  uint32_t start;     /* +0x04: pool SDRAM range start */
  uint32_t end;       /* +0x08: pool SDRAM range end (inclusive) */
  int32_t  pool_id;   /* +0x0c: REALOS kernel memory pool ID */
  uint32_t size;      /* +0x10: pool size in bytes */
} RtosMemPoolSlot;
_Static_assert(sizeof(RtosMemPoolSlot) == 0x14, "RtosMemPoolSlot size");
_Static_assert(offsetof(RtosMemPoolSlot, start) == 0x04, "RtosMemPoolSlot.start");
_Static_assert(offsetof(RtosMemPoolSlot, end) == 0x08, "RtosMemPoolSlot.end");
_Static_assert(offsetof(RtosMemPoolSlot, pool_id) == 0x0c, "RtosMemPoolSlot.pool_id");
_Static_assert(offsetof(RtosMemPoolSlot, size) == 0x10, "RtosMemPoolSlot.size");

typedef struct RtosHeapPool {
  RtosMemPoolSlot slots[7];     /* +0x00..+0x8b: 7 x 0x14-byte pool descriptors */
  int32_t         active_count; /* +0x8c: number of initialized pools */
} RtosHeapPool;
_Static_assert(sizeof(RtosHeapPool) == 0x90, "RtosHeapPool size");
_Static_assert(offsetof(RtosHeapPool, active_count) == 0x8c, "RtosHeapPool.active_count");

RtosHeapPool *get_system_heap(void);
uint32_t      mempool_get_block(RtosHeapPool *self, void *alloc_size, int pool_idx);
uint32_t      mempool_release_block(RtosHeapPool *self, void *block_ptr);
RtosHeapPool *rtos_heap_pool_new(RtosHeapPool *self);
void          rtos_heap_pool_delete(RtosHeapPool *self, uint flags);
void          rtos_heap_pool_init_slots(RtosHeapPool *self);

#endif /* K10D_RTOS_HEAP_POOL_H */
