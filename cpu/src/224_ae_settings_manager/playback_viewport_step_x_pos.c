/* @k10d playback_viewport_step_x_pos @ 0x104bcb20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t playback_viewport_step_x_pos(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  uint32_t auStack_18 [4];
  
  iVar1 = playback_viewport_get_pan_step((uint32_t)param_1);
  iVar2 = playback_viewport_can_step_x_pos(param_1);
  if (iVar2 != 0) {
    param_1[0xe] = param_1[0xe] + iVar1;
    iVar2 = return_first_word_1045c514(param_1);
    playback_viewport_get_crop_dim(auStack_18,param_1);
    iVar3 = return_first_word_1045c514(auStack_18);
    free_heap_if_flagged_1045c402(auStack_18,2);
    if (iVar2 < (int)((iVar3 >> 1) + param_1[0x15] + param_1[0xe])) {
      param_1[0xe] = param_1[0xe] + iVar1;
    }
  }
  bVar4 = playback_viewport_can_step_y_neg(param_1);
  if (!bVar4) {
    param_1[0xf] = param_1[0xf] - iVar1;
  }
  bVar4 = playback_viewport_can_step_y_pos(param_1);
  if (!bVar4) {
    param_1[0xf] = param_1[0xf] + iVar1;
  }
  return 1;
}
