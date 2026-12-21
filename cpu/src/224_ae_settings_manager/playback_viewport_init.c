/* @k10d playback_viewport_init @ 0x104bb540
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes five helper functions on param_1, passing subsets of the six input parameters
 *   to each.
 * summary:
 *   The function takes an object pointer (param_1) and five additional values, then calls
 *   five callees in sequence: playback_viewport_reset_pan with the object,
 *   playback_viewport_set_lcd_dim with the object and two 16-bit halves of
 *   param_2/param_3, playback_viewport_set_src_dim with the object, param_4, and param_5,
 *   playback_viewport_fit_to_lcd with just the object, and playback_viewport_set_zoom_pct with
 *   the object and param_6. No local state is modified; all work is delegated to the
 *   callees. The pattern suggests a composite operation on a data structure where each
 *   callee handles a distinct field or sub-operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void playback_viewport_init(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5,uint16_t param_6)

{
  playback_viewport_reset_pan((int)param_1);
  playback_viewport_set_lcd_dim((int)param_1,((uint16_t)param_2),((uint16_t)param_3));
  playback_viewport_set_src_dim(param_1,param_4,param_5);
  playback_viewport_fit_to_lcd(param_1);
  playback_viewport_set_zoom_pct((int)param_1,param_6);
  return;
}
