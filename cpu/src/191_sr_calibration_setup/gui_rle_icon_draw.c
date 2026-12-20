/* @k10d gui_rle_icon_draw @ 0x1048e410
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Checks a pointer field and a flag byte to call one of two helper functions.
 * summary:
 *   The function reads an integer at offset 4 of the object; if non-zero, it checks a byte
 *   at offset 0x18. If the byte is zero, it calls gui_rle_icon_draw_opaque; otherwise, it
 *   calls gui_rle_icon_draw_alpha. The callees are not yet named, so the specific
 *   subsystem behavior is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_rle_icon_draw(cls_105b3ea0 *param_1)
{
  if (param_1->field_0x4 != 0) {
    if (param_1->field_0x18 == '\0') {
      gui_rle_icon_draw_opaque((ushort *)(uint32_t)param_1);
    }
    else {
      gui_rle_icon_draw_alpha((ushort *)(uint32_t)param_1);
    }
  }
  return;
}
