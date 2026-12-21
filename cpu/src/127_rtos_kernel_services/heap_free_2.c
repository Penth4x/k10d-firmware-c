/* @k10d heap_free_2 @ 0x10459e72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_heap_pool.h"

void heap_free_2(void *block)

{
  void *pool_desc;

  if (block != 0) {
    pool_desc = (void *)get_system_heap();
    mempool_release_block(pool_desc, block);
  }
  return;
}
