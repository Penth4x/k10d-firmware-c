/* @k10d gui_text_set_buffer_copy @ 0x10493e06
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Copies four consecutive 32-bit words from param_2 to a stack buffer and passes the
 *   buffer to a helper.
 * summary:
 *   The function performs a small backward loop that copies 16 bytes (four int-sized words)
 *   from the memory pointed to by param_2 into a local stack array. It then calls
 *   gui_text_set_buffer with param_1 and a pointer to the second element of the
 *   local array. The specific role of the data or the helper is not determinable from the
 *   provided pseudocode and unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_text_set_buffer_copy(int *raw_self, void *src, uint32_t style)
{
  GuiTextBuffer copy;

  copy = *(const GuiTextBuffer *)src;
  gui_text_set_buffer(raw_self, (int *)(void *)&copy, style);
}
