/* @k10d call_three_init_helpers_103b3d7a @ 0x103b3d7a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 050_debug_settings_menu (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions in sequence, passing param_1 and param_1+8 to two of
 *   them.
 * summary:
 *   The function acts as a wrapper that calls ui_screen_process_pair_array with no
 *   arguments, then ui_screen_clear_pair_array with param_1 + 8, and finally
 *   clear_struct_field_at_offset_8 with param_1. The specific roles of these callees are
 *   unknown, so the function's purpose is described mechanically as a sequence of calls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void call_three_init_helpers_103b3d7a(cls_10566478 *param_1)

{
  ui_screen_process_pair_array();
  ui_screen_clear_pair_array((int)(&param_1->field5_0x8));
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return;
}
