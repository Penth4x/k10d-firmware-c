#ifndef __K10D_ALIGNED_POOL_BUF_H__
#define __K10D_ALIGNED_POOL_BUF_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

typedef struct AlignedPoolBuf {
    uint32_t  alloc_size;  /* +0x00: requested_size + 0x0f */
    uintptr_t raw_ptr;     /* +0x04: raw mempool_get_block() pointer */
    uint32_t  max_retries; /* +0x08: retry budget on OOM */
    uint32_t  retry_delay; /* +0x0c: delay passed between retries */
    uint32_t  status;      /* +0x10: 0=ok, 1=zero_req, 2=oom */
    uint32_t  vtable;      /* +0x14: 0x105b934c */
} AlignedPoolBuf;

_Static_assert(sizeof(AlignedPoolBuf) == 0x18, "AlignedPoolBuf size");
_Static_assert(offsetof(AlignedPoolBuf, alloc_size) == 0x00, "alloc_size");
_Static_assert(offsetof(AlignedPoolBuf, raw_ptr) == 0x04, "raw_ptr");
_Static_assert(offsetof(AlignedPoolBuf, max_retries) == 0x08, "max_retries");
_Static_assert(offsetof(AlignedPoolBuf, retry_delay) == 0x0c, "retry_delay");
_Static_assert(offsetof(AlignedPoolBuf, status) == 0x10, "status");
_Static_assert(offsetof(AlignedPoolBuf, vtable) == 0x14, "vtable");

AlignedPoolBuf *aligned_pool_buf_new(AlignedPoolBuf *self);
AlignedPoolBuf *aligned_pool_buf_new_alloc(AlignedPoolBuf *self, uint32_t size);
void            aligned_pool_buf_delete(AlignedPoolBuf *self, uint flags);
uint            aligned_pool_buf_alloc(AlignedPoolBuf *self, int size);
uint            aligned_pool_buf_get_ptr(AlignedPoolBuf *self);
int             aligned_pool_buf_get_size(AlignedPoolBuf *self);
void            aligned_pool_buf_release(AlignedPoolBuf *self);

#endif /* __K10D_ALIGNED_POOL_BUF_H__ */
