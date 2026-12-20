/* @k10d update_field_at_offset_0x20 @ 0x10470b04
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 162_sr_actuator_control (unit names are model-proposed)
 * purpose:
 *   Reads a value from param_1+0x20, transforms it via osd_display_driver_get_layer_b_fb, and
 *   writes the result back to the same location.
 * summary:
 *   The function extracts a 32-bit value from offset 0x20 of the object pointed to by
 *   param_1. It passes this value to osd_display_driver_get_layer_b_fb to compute a new value. It
 *   then calls osd_display_driver_clear_fb with the original field address, the computed value, and the
 *   constant 1, likely to store or update the field. The specific roles of the callees are
 *   unknown, so the operation is described mechanically as a read-transform-write cycle on
 *   a specific struct member.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_display_driver.h"

void update_field_at_offset_0x20(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)));
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x20)),uVar1,1);
  return;
}
