/* @k10d osd_display_driver_set_layer_b_fb @ 0x1048f96e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 193_sr_state_machine (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void osd_display_driver_set_layer_b_fb(int param_1,int param_2)

{
  display_set_layer_b_frame(*(uint32_t *)(param_1 + 0x14),param_2);
  return;
}
