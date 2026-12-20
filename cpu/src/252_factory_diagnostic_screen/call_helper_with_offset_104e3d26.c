/* @k10d call_helper_with_offset_104e3d26 @ 0x104e3d26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 252_factory_diagnostic_screen (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper with a pointer from another helper and an offset of param_2
 *   plus 9.
 * summary:
 *   The function retrieves a pointer by calling dcf_ext_registry_get_instance. It then
 *   passes that pointer and the value (param_2 + 9) cast to a pointer to
 *   dcf_ext_registry_find_by_ext. The return value of dcf_ext_registry_find_by_ext is
 *   returned directly. The specific roles of the callees are unknown, so the mechanical
 *   behavior is a simple wrapper around these two calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"

uint32_t call_helper_with_offset_104e3d26(void *param_1,int param_2)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)dcf_ext_registry_get_instance();
  uVar2 = dcf_ext_registry_find_by_ext((DcfExtRegistry *)pvVar1,(char *)(param_2 + 9));
  return uVar2;
}
