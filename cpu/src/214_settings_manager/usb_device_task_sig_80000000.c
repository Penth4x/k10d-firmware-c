/* @k10d set_flag_on_object_field_104b3696 @ 0x104b3696
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_device_task_sig_80000000(cls_105b7f68 *param_1)

{
  set_flg_obj((void *)param_1->field_0x44, 0x80000000);
  return;
}
