/* @k10d dcf_req_router_cmd_0x1000e @ 0x1047d5ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves an object pointer and invokes a virtual method at vtable offset 0xcc with
 *   three arguments.
 * summary:
 *   Calls dcf_req_router_select_handler with param_1 and param_3 to obtain an object pointer.
 *   Extracts the vtable from the object's first word and the this-adjustment from offset
 *   200 (0xc8). Invokes the virtual function at vtable slot 0xcc (slot 20) with the
 *   adjusted object pointer and params 2, 3, and 4. The specific subsystem is not
 *   identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_router_cmd_0x1000e(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_req_router_select_handler((int)param_1,param_3);
  (((vtbl_entry*)(*piVar1))[25].fn)
            ((int)piVar1 + (int)*(short *)(*piVar1 + 200),param_2,param_3,param_4);
  return;
}
