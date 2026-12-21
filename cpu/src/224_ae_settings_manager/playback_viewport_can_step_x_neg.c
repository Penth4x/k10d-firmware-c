/* @k10d playback_viewport_can_step_x_neg @ 0x104bcbec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool playback_viewport_can_step_x_neg(int param_1)

{
  return 0 < *(int *)(param_1 + 0x40);
}
