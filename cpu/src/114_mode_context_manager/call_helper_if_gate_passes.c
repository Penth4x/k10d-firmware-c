/* @k10d call_helper_if_gate_passes @ 0x1042fd8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 114_mode_context_manager (unit names are model-proposed)
 * purpose:
 *   Checks a gate condition via app_mode_activate and conditionally invokes
 *   svc_menu_host_check_konami with a pointer from svc_menu_mgr_get_instance.
 * summary:
 *   The function first calls app_mode_activate with param_1 and the constant 3. If the
 *   result is non-zero, it retrieves a pointer from svc_menu_mgr_get_instance, dereferences the
 *   second word of that structure, and passes it along with param_2 to
 *   svc_menu_host_check_konami. The return value of svc_menu_host_check_konami is
 *   returned, or 0 if the initial check fails. The specific roles of the callees are
 *   unknown, so the behavior is described mechanically.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_menu_host.h"
#include "service_menu_mgr.h"

uint32_t call_helper_if_gate_passes(uint32_t param_1,void *param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = app_mode_activate(param_1,3);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = (int)(uintptr_t)svc_menu_mgr_get_instance();
    uVar2 = svc_menu_host_check_konami((ServiceMenuHost *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),param_2);
  }
  return uVar2;
}
