/* @k10d dcf_req_router_cmd_0x10008_a @ 0x1047d3d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_router_cmd_0x10008_a(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[14].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[14].adj,param_2,param_3,param_4);
  return;
}
