/* @k10d call_single_helper_on_param @ 0x1052ba4c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes osd_display_driver_is_on with the first argument passed through unchanged.
 * summary:
 *   One-line wrapper that forwards *param_1 to osd_display_driver_is_on and returns. No other
 *   operations, no side effects visible in this function. The role of osd_display_driver_is_on
 *   is unknown, so the camera subsystem cannot be inferred.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_display_driver.h"

uint8_t call_single_helper_on_param(uint32_t *param_1)

{
  return osd_display_driver_is_on((OsdDisplayDriver *)(uintptr_t)(*param_1));
}
