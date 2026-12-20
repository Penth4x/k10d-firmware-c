/* @k10d nv_settings_mgr_validate_all @ 0x104835b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three consecutive helper functions with the same object pointer argument.
 * summary:
 *   The function takes a single void pointer and passes it to three callees in sequence:
 *   nv_settings_mgr_validate_block0, nv_settings_mgr_validate_block1, and
 *   nv_settings_mgr_validate_modules. It is called as virtual method slot 3 of class
 *   cls_105ab8ac. No return value is produced and no other side effects are visible in the
 *   pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_mgr_validate_all(void *param_1)

{
  nv_settings_mgr_validate_block0(param_1);
  nv_settings_mgr_validate_block1(param_1);
  nv_settings_mgr_validate_modules(param_1);
  return;
}
