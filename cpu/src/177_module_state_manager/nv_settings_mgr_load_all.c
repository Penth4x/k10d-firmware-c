/* @k10d nv_settings_mgr_load_all @ 0x1048359c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions in sequence, passing param_1 to the last two.
 * summary:
 *   The function takes a single pointer argument and calls nv_settings_mgr_load_block0
 *   with no arguments, then calls nv_settings_mgr_load_block1 and
 *   nv_settings_mgr_load_modules, both receiving param_1. The specific
 *   roles of the callees are unknown, so the overall purpose is a sequential initialization
 *   or setup routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_mgr_load_all(void *param_1)

{
  nv_settings_mgr_load_block0((uint32_t)param_1);
  nv_settings_mgr_load_block1(param_1);
  nv_settings_mgr_load_modules(param_1);
  return;
}
