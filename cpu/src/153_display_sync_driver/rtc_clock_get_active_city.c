/* @k10d rtc_clock_get_active_city @ 0x1046cc10
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 153_display_sync_driver (unit names are model-proposed)
 * purpose:
 *   Calls a predicate on param_1 and branches to one of two handlers based on the boolean
 *   result.
 * summary:
 *   The function invokes rtc_clock_is_dest_active(param_1) to obtain a boolean condition.
 *   If true, it calls rtc_clock_get_dest_city(param_1); otherwise, it calls
 *   rtc_clock_get_home_city(param_1). It returns the value from the executed
 *   handler in r4. The specific subsystem is not identifiable from the pseudocode or callee
 *   names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t rtc_clock_get_active_city(int param_1)

{
  bool bVar2;
  uint32_t uVar1;
  
  bVar2 = rtc_clock_is_dest_active(param_1);
  if (bVar2) {
    uVar1 = rtc_clock_get_dest_city(param_1);
  }
  else {
    uVar1 = rtc_clock_get_home_city(param_1);
  }
  return uVar1;
}
