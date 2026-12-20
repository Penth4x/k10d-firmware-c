/* @k10d dcf_req_router_cmd_0x10032 @ 0x1047d42a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves two objects via helper functions and invokes a virtual method on each with the
 *   same two parameters.
 * summary:
 *   The function calls dcf_req_router_get_host_handler and dcf_req_router_get_media_or_fallback to obtain object
 *   pointers. It then performs Cfront-style virtual calls on each object, using vtable
 *   offsets 0x8c and 0x84 respectively, passing param_2 and param_3 as arguments. The this-
 *   pointer is adjusted by the short value stored at vtable offsets 0x88 and 0x80.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_router_cmd_0x10032(cls_105aac00 *param_1,uint32_t param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_get_host_handler(param_1);
  (((vtbl_entry*)(*piVar1))[17].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[17].adj,param_2,param_3);
  piVar1 = (int *)dcf_req_router_get_media_or_fallback(param_1,param_3);
  (((vtbl_entry*)(*piVar1))[16].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[16].adj,param_2,param_3);
  return;
}
