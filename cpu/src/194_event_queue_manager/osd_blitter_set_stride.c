/* @k10d osd_blitter_set_stride @ 0x10490064
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void osd_blitter_set_stride(int param_1)

{
  store_param2_to_dat_400403d4(*(uint32_t *)(param_1 + 0x14),0xff00);
  return;
}
