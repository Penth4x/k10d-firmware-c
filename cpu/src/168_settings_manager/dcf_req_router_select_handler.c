/* @k10d dcf_req_router_select_handler @ 0x1047d652
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state value via a helper and branches to one of two handlers based on the
 *   result.
 * summary:
 *   The function calls cpucom_status_ctx_get_field with the value at offset 0x14 of param_1
 *   and argument 1. If the result is 2, it calls cpucom_status_ctx_get_field again with
 *   argument 5. If that second call does not return 1, it invokes dcf_req_router_get_host_handler
 *   with param_1; otherwise, it invokes dcf_req_router_get_media_or_fallback with param_1 and param_2. The
 *   return value is passed through from the selected handler.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_ctx.h"

int dcf_req_router_select_handler(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), 1);
  if ((iVar1 == 2) && (iVar1 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((void *)(*(uint32_t *)(param_1 + 0x14))), 5), iVar1 != 1)) {
    iVar1 = dcf_req_router_get_host_handler((void *)param_1);
  }
  else {
    iVar1 = dcf_req_router_get_media_or_fallback((void *)param_1,param_2);
  }
  return iVar1;
}
