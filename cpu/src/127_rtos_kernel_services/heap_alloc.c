/* @k10d heap_alloc @ 0x10459e10
 * name: verified (structural evidence: disassembly: get_system_heap then mempool_get_block((RtosHeapPool *)heap, size, 3); constructors call it and store a vtable into the result)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates param_1 bytes from the system heap (pool set from get_system_heap, mode 3);
 *   also the operator new behind constructors.
 * summary:
 *   VERIFIED: disassembly: get_system_heap then mempool_get_block((RtosHeapPool *)heap, size, 3);
 *   constructors call it and store a vtable into the result
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"

void * heap_alloc(void *alloc_size)
{
  uint8_t *heap_desc;
  uint32_t block_ptr;

  heap_desc = (uint8_t *)get_system_heap();
  block_ptr = mempool_get_block((RtosHeapPool *)heap_desc, alloc_size, 3);
  return (void *)block_ptr;
}
