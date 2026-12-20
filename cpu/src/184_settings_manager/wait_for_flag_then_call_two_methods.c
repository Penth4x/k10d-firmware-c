/* @k10d wait_for_flag_then_call_two_methods @ 0x10489c0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

void wait_for_flag_then_call_two_methods(cls_105b3928 *param_1)

{
  char cVar1;
  
  cVar1 = param_1->field_0x68;
  while (cVar1 == '\0') {
    check_kernel_call_success_10459fea(0x1);
    cVar1 = param_1->field_0x68;
  }
  svc_screen_clear_osd((SvcScreenBase *)(uintptr_t)((int)param_1));
  svc_screen_disable_display((SvcScreenBase *)(uintptr_t)((int)param_1));
  return;
}
