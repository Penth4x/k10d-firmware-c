/* @k10d release_heap_block_1047f9bc @ 0x1047f9bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void release_heap_block_1047f9bc(cls_105c0074 *block_ptr)

{
  void *heap;

  heap = (void *)get_system_heap();
  mempool_release_block(heap,block_ptr);
  return;
}
