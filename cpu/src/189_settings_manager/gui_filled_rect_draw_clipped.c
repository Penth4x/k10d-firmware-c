/* @k10d gui_filled_rect_draw_clipped @ 0x1048d4b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 189_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper function when the integer at offset 4 of the passed structure is non-
 *   zero.
 * summary:
 *   Checks the 4-byte field at param_1 + 4. If it is not zero, calls
 *   gui_filled_rect_draw_sw with no arguments. Returns void. The role of the field and the
 *   callee is not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_filled_rect_draw_clipped(int param_1, uint32_t param_x1)
{
  if (*(int *)(param_1 + 4) != 0) {
    gui_filled_rect_draw_sw((ushort *)(uint32_t)param_1);
  }
  return;
}
