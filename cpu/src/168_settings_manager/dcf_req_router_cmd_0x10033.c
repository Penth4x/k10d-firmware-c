/* @k10d dcf_req_router_cmd_0x10033 @ 0x1047d46e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_router_cmd_0x10033(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_get_media_or_fallback(param_1,param_3);
  (((vtbl_entry*)(*piVar1))[17].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[17].adj,param_2,param_3);
  piVar1 = (int *)dcf_req_router_get_host_handler(param_1);
  (((vtbl_entry*)(*piVar1))[16].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[16].adj,param_2,param_3);
  return;
}
