/* @k10d free_object_if_flag_set_1041a9ec @ 0x1041a9ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void free_object_if_flag_set_1041a9ec(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x1059c950/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
