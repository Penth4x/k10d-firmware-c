/* @k10d dcf_settings_proxy_get_slot_field_b @ 0x1048332c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Refreshes the settings working copy, calls an unknown helper with param_2, and passes
 *   the result to another helper.
 * summary:
 *   The function first calls settings_refresh_working_copy on the object at param_1+4 to
 *   update the local settings state. It then calls dcf_settings_proxy_map_slot with the
 *   original parameters and passes the result, along with the settings pointer, to
 *   call_helper_with_offset_arg_10484d88. The final return value comes from
 *   call_helper_with_offset_arg_10484d88. The specific camera subsystem is not identifiable
 *   from the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dcf_settings_proxy_get_slot_field_b(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  settings_refresh_working_copy(*(void **)(param_1 + 4));
  iVar3 = *(int *)(param_1 + 4);
  iVar1 = dcf_settings_proxy_map_slot(param_1,param_2);
  uVar2 = call_helper_with_offset_arg_10484d88(iVar3,iVar1);
  return uVar2;
}
