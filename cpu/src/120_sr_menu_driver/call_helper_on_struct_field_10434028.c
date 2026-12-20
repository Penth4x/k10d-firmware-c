/* @k10d call_helper_on_struct_field_10434028 @ 0x10434028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_validate_modules.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer (iVar1). It then
 *   dereferences the pointer at offset +4 and passes that 32-bit value as the sole argument
 *   to nv_settings_mgr_validate_modules. No other side effects or state modifications are
 *   visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

void call_helper_on_struct_field_10434028(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_validate_modules((char *)(*(uint32_t *)(iVar1 + 4)));
  return;
}
