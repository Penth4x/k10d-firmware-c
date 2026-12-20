/* @k10d svc_menu_host_request_exit @ 0x1048619c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 179_settings_module_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Struct "cls_105b2b70": ignoring overlapping field "field_0x8" */

void svc_menu_host_request_exit(cls_105b2b70 *param_1)

{
  set_flg_obj((void *)&param_1->field_0x48, 0x1);
  return;
}
