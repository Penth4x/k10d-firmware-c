/* @k10d playback_viewport_set_lcd_dim @ 0x104bc2b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void playback_viewport_set_lcd_dim(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x28) = param_2;
  *(uint16_t *)(param_1 + 0x2a) = param_3;
  return;
}
