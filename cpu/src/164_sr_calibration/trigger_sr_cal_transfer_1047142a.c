/* @k10d trigger_sr_cal_transfer_1047142a @ 0x1047142a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Reads a value from param_1+0x54, transforms it via osd_display_driver_get_layer_b_fb, and
 *   writes the result back through osd_display_driver_clear_fb.
 * summary:
 *   The function dereferences the pointer at offset 0x54 of the object in param_1, passes
 *   it to osd_display_driver_get_layer_b_fb to compute a new value, and then calls osd_display_driver_clear_fb
 *   with the original pointer, the computed value, and the constant 1. It acts as a small
 *   accessor/updater for a specific field within a larger structure. The callees are not
 *   named, so the specific subsystem role is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_display_driver.h"

void trigger_sr_cal_transfer_1047142a(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x54)));
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x54)),uVar1,1);
  return;
}
