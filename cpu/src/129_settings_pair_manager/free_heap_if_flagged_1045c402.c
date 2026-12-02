/* @k10d free_heap_if_flagged_1045c402 @ 0x1045c402
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void free_heap_if_flagged_1045c402(void *ptr, uint free_flags)

{
  if ((ptr != 0) && ((free_flags & 1) != 0)) {
    heap_free((void *)ptr);
  }
}
