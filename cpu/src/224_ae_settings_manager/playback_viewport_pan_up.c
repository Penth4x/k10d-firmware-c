/* @k10d playback_viewport_pan_up @ 0x104bb71a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 4-state field at offset 0x2c of the object and calls one of four handlers based
 *   on its value.
 * summary:
 *   The function loads an integer from param_1 + 0x2c and branches on it: 0 calls
 *   playback_viewport_step_y_neg(param_1), 1 calls playback_viewport_step_x_pos(), 2
 *   calls playback_viewport_step_y_pos(param_1), and 3 calls
 *   playback_viewport_step_x_neg(). No other values are handled. The callees are unnamed, so the
 *   specific subsystem (e.g., exposure mode, AF state) cannot be confirmed from this code
 *   alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void playback_viewport_pan_up(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_y_neg(param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_y_pos(param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  return;
}
