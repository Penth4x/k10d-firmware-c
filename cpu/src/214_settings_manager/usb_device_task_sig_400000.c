/* @k10d call_helper_and_set_flag_104b3462 @ 0x104b3462
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_device_task_sig_400000(cls_105b7f68 *param_1)

{
  usb_device_task_abort_pipes((uint32_t)param_1);
  set_flg_obj((void *)param_1->field_0x44, 0x400000);
  return;
}
