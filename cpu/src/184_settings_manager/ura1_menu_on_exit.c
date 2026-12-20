/* @k10d ura1_menu_on_exit @ 0x10488438
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

void ura1_menu_on_exit(cls_105b3370 *param_1)

{
  ura1_menu_clear_ok_flag(param_1);
  ura1_menu_clear_lr_flag(param_1);
  param_1->field_0x53 = 0;
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)param_1));
  return;
}
