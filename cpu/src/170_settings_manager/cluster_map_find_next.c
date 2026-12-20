/* @k10d cluster_map_find_next @ 0x1047e496
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Adds one to the second argument and forwards both to cluster_map_scan_fwd, returning
 *   its result.
 * summary:
 *   This is a thin wrapper that increments param_2 by 1 and passes the adjusted value along
 *   with param_1 to cluster_map_scan_fwd. The return value of the callee is passed
 *   directly back to the caller. No other side effects or memory accesses are visible in
 *   this function.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cluster_map_find_next(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = cluster_map_scan_fwd(param_1,param_2 + 1);
  return uVar1;
}
