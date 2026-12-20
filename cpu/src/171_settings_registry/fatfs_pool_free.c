/* @k10d fatfs_pool_free @ 0x1047f9bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fatfs_pool_free(void *block_ptr)

{
  void *heap;

  heap = (void *)get_system_heap();
  mempool_release_block(heap,block_ptr);
  return;
}
