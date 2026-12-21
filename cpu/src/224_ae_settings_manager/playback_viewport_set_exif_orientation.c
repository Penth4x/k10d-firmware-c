/* @k10d playback_viewport_set_exif_orientation @ 0x104bb5ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Transforms the second argument via a helper and stores the result into the first
 *   argument.
 * summary:
 *   The function calls playback_viewport_exif_orient_to_rot with param_2 to compute a value,
 *   then passes param_1 and that computed value to playback_viewport_set_rotation. It acts as a
 *   simple two-step wrapper that derives a value from an input and applies it to a target
 *   object or memory location. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void playback_viewport_set_exif_orientation(void *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = playback_viewport_exif_orient_to_rot(param_2);
  playback_viewport_set_rotation(param_1,uVar1);
  return;
}
