/* @k10d call_helper_on_struct_field_10434076 @ 0x10434076
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a struct pointer and invokes a helper on its second field.
 * summary:
 *   Calls factory_test_host_mgr_get_instance to obtain a pointer, then dereferences the
 *   second word (offset +4) of that structure and passes it as the sole argument to
 *   factory_test_host_trigger_and_wait. No other side effects are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host_mgr.h"
#include "factory_test_host.h"

void call_helper_on_struct_field_10434076(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = (uint32_t)(uintptr_t)factory_test_host_mgr_get_instance();
  factory_test_host_trigger_and_wait((FactoryTestHost *)(uintptr_t)(*(void **)(iVar1 + 4)));
  return;
}
