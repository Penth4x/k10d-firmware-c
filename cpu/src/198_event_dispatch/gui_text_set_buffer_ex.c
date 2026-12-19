/* @k10d gui_text_set_buffer_ex @ 0x10493df8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Forwards its first two arguments to a single callee and ignores the remaining three
 *   parameters.
 * summary:
 *   The function takes five parameters but only passes param_1 and param_2 to
 *   gui_text_set_buffer_copy, then returns. The callee's role is unknown, so the
 *   wrapper's behavior is purely mechanical forwarding. No side effects beyond the callee
 *   invocation are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_text_set_buffer_ex(int *raw_self, void *src, uint32_t unused1, uint32_t unused2, uint16_t len)
{
  gui_text_set_buffer_copy(raw_self, src, (uint32_t)len);
}
