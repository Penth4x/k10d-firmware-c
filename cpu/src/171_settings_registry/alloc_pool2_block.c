/* @k10d alloc_pool2_block @ 0x1047f99c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t alloc_pool2_block(void *alloc_size)

{
  void *heap_base;
  uint32_t block;

  heap_base = (void *)get_system_heap();
  block = mempool_get_block(heap_base, alloc_size, 2);
  return block;
}
