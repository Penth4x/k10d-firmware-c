/* @k10d playback_viewport_pan_right @ 0x104bb7f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the int at offset 0x2c of param_1 and dispatches to one of four handlers based on
 *   its value 0-3.
 * summary:
 *   The function loads *(int*)(param_1+0x2c) and branches: value 0 calls
 *   playback_viewport_step_x_pos, 1 calls playback_viewport_step_y_pos(param_1), 2
 *   calls playback_viewport_step_x_neg, and 3 calls
 *   playback_viewport_step_y_neg(param_1). No other values are handled. The four
 *   callees are unnamed, so the subsystem role cannot be determined from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void playback_viewport_pan_right(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_y_pos(param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_y_neg(param_1);
  }
  return;
}
