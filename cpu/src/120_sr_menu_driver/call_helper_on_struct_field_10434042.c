/* @k10d call_helper_on_struct_field_10434042 @ 0x10434042
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_load_modules.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer, dereferences the offset 4
 *   field of that structure, and passes the resulting value as an argument to
 *   nv_settings_mgr_load_modules. No other side effects or global state
 *   modifications are visible in the pseudocode. The specific roles of the callees and the
 *   data structure are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

void call_helper_on_struct_field_10434042(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_load_modules((char *)(*(uint32_t *)(iVar1 + 4)));
  return;
}
