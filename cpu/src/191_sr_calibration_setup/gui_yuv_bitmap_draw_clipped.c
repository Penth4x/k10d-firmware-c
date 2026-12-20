/* @k10d gui_yuv_bitmap_draw_clipped @ 0x1048d928
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Calls a helper function if the second field of the passed structure is non-zero.
 * summary:
 *   Checks the integer at offset 4 of the object pointed to by param_1. If it is not zero,
 *   it invokes gui_yuv_bitmap_draw_sw with no arguments. The function returns void and has
 *   no other side effects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_yuv_bitmap_draw_clipped(int param_1)
{
  if (*(int *)(param_1 + 4) != 0) {
    gui_yuv_bitmap_draw_sw((ushort *)(uint32_t)param_1);
  }
  return;
}
