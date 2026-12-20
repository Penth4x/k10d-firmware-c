/* @k10d toggle_state_via_param_flag @ 0x10471452
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 164_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Branches on param_2 to either query and update a field at offset 0x54 or call a helper
 *   and reset the field.
 * summary:
 *   If param_2 is zero, it reads the value at param_1+0x54, passes it to
 *   osd_display_driver_get_layer_a_fb, and writes the result back via osd_display_driver_clear_fb. Otherwise, it
 *   calls allocate_display_buffers_and_enable with param_1 and calls
 *   osd_blitter_configure_readout with the value at param_1+0x54 and two zeros. The
 *   function acts as a state toggle or mode switch based on the second argument.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"

void toggle_state_via_param_flag(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = osd_display_driver_get_layer_a_fb((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x54)));
    osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x54)),uVar1,0);
  }
  else {
    allocate_display_buffers_and_enable(param_1);
    osd_blitter_configure_readout((void *)(uintptr_t)*(uint32_t *)(param_1 + 0x54),0,0);
  }
  return;
}
