/* @k10d playback_viewport_pan_down @ 0x104bb764
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the int at offset 0x2c of param_1 and calls one of four handlers based on its
 *   value 0-3.
 * summary:
 *   A simple switch/dispatcher on the 4th int field of a struct passed in param_1. Values 0
 *   and 2 pass param_1 to their handlers (playback_viewport_step_y_pos,
 *   playback_viewport_step_y_neg); values 1 and 3 call handlers with no argument
 *   (playback_viewport_step_x_neg, playback_viewport_step_x_pos). No default case; values outside 0-3
 *   do nothing. The four callees are unnamed, so the subsystem role is not determinable
 *   from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void playback_viewport_pan_down(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x2c);
  if (iVar1 == 0) {
    playback_viewport_step_y_pos(param_1);
  }
  else if (iVar1 == 1) {
    playback_viewport_step_x_neg((void *)(uint32_t)param_1);
  }
  else if (iVar1 == 2) {
    playback_viewport_step_y_neg(param_1);
  }
  else if (iVar1 == 3) {
    playback_viewport_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  return;
}
