/* @k10d heap_free_if_flagged @ 0x10459282
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void heap_free_if_flagged(void *block_ptr,uint flags)

{
  /* free the block only when bit 0 of flags is set */
  if ((block_ptr != 0) && ((flags & 1) != 0)) {
    heap_free((void *)block_ptr);
  }
  return;
}
