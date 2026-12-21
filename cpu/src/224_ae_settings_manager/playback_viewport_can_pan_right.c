/* @k10d playback_viewport_can_pan_right @ 0x104bba12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint playback_viewport_can_pan_right(void *param_1)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  iVar2 = *(int *)((int)param_1 + 0x2c);
  uVar1 = 0;
  if (iVar2 == 0) {
    uVar1 = playback_viewport_can_step_x_pos((uint32_t *)(uint32_t)param_1);
  }
  else if (iVar2 == 1) {
    bVar3 = playback_viewport_can_step_y_pos(param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 2) {
    bVar3 = playback_viewport_can_step_x_neg((int)param_1);
    uVar1 = (uint)bVar3;
  }
  else if (iVar2 == 3) {
    bVar3 = playback_viewport_can_step_y_neg(param_1);
    uVar1 = (uint)bVar3;
  }
  return uVar1;
}
