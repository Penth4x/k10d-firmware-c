/* @k10d nv_settings_mgr_reset_all_defaults @ 0x10483586
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions in sequence, passing the input pointer to the last two.
 * summary:
 *   The function takes a void pointer argument and calls nv_settings_mgr_reset_block0
 *   with no arguments, then calls nv_settings_mgr_reset_block1 and
 *   nv_settings_mgr_reset_modules, both receiving the original pointer. The
 *   specific roles of the callees are unknown, so the operation is described mechanically
 *   as a sequence of three calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_mgr_reset_all_defaults(void *param_1)

{
  nv_settings_mgr_reset_block0((uint32_t)param_1);
  nv_settings_mgr_reset_block1(param_1);
  nv_settings_mgr_reset_modules(param_1);
  return;
}
