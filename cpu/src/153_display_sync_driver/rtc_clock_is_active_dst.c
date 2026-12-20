/* @k10d rtc_clock_is_active_dst @ 0x1046cc2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calls a first predicate and branches to one of two secondary predicates based on its
 *   result.
 * summary:
 *   The function takes a single integer argument and passes it to
 *   rtc_clock_is_dest_active. If that call returns true, it calls
 *   rtc_clock_is_dest_dst; otherwise it calls rtc_clock_is_home_dst. The boolean
 *   result of the secondary call is returned as an unsigned integer. No camera-specific
 *   subsystem is identifiable from the available callees or code structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint rtc_clock_is_active_dst(int param_1)

{
  bool bVar1;
  
  bVar1 = rtc_clock_is_dest_active(param_1);
  if (bVar1) {
    bVar1 = rtc_clock_is_dest_dst(param_1);
  }
  else {
    bVar1 = rtc_clock_is_home_dst(param_1);
  }
  return (uint)bVar1;
}
