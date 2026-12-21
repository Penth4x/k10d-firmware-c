/* @k10d heap_free @ 0x10459e30
 * name: verified (structural evidence: decomp: FUN_10459b3e gets the heap, FUN_10459bb8 releases param_1; rtos_mailbox_send heap_alloc's a block and frees it here on send failure)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Frees a heap block (no-op on NULL); also the operator delete called by C++ deleting
 *   destructors (store vtable, then free if flags&1).
 * summary:
 *   VERIFIED: decomp: get_system_heap gets the heap, mempool_release_block releases
 *   param_1; rtos_mailbox_send heap_alloc's a block and frees it here on send failure
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"

/* Activation call (1141 callers): makes menu items visible. Gated by (param2&1) in classic ctor */

uint32_t heap_free(void *block_ptr)

{
    void *heap;

    if (block_ptr != 0) {
        heap = (void *)get_system_heap();
        return mempool_release_block(heap, block_ptr);
    }
    return 0;
}
