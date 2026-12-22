/* @k10d call_helper_on_struct_field_10433fa6 @ 0x10433fa6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from nv_settings_subsystem_get_instance and passes its second word to
 *   nv_settings_mgr_reset_block0.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance to obtain a pointer, dereferences offset +4 of
 *   that pointer, and passes the resulting 32-bit value as the sole argument to
 *   nv_settings_mgr_reset_block0. No other side effects or state modifications are
 *   visible in the pseudocode. The caller is dispatch_power_off_steps.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_mgr.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

void call_helper_on_struct_field_10433fa6(uint32_t param_x0)

{
  int iVar1;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_reset_block0(*(NvSettingsMgr **)(iVar1 + 4));
  return;
}
