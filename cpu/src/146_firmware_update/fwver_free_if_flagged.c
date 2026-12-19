/* @k10d free_heap_block_if_flagged_10467726 @ 0x10467726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 146_firmware_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void free_heap_block_if_flagged_10467726(int raw_self,uint arg2)

{
  if ((raw_self != 0) && ((arg2 & 1) != 0)) {
    heap_free((void *)(raw_self));
  }
  return;
}
