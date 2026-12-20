/* @k10d gui_slider_bar_draw @ 0x1048ebbe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Invokes gui_slider_bar_render when the object's 4th field (offset +4) is non-
 *   zero.
 * summary:
 *   Checks the int at param_1+4; if it is not zero, calls the single callee
 *   gui_slider_bar_render. This is virtual slot 2 of cls_105b3ec0. No other side
 *   effects or globals are touched.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_slider_bar_draw(cls_105b3ec0 *param_1)
{
  if (param_1->field_0x4 != 0) {
    gui_slider_bar_render((ushort *)(uint32_t)param_1);
  }
  return;
}
