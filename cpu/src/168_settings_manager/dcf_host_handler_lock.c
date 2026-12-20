/* @k10d dcf_host_handler_lock @ 0x1047cd94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_host_handler_lock(cls_105aaa50 *param_1)

{
  set_flag_and_call_helper_10482dbc(param_1->field_0x28);
  return;
}
