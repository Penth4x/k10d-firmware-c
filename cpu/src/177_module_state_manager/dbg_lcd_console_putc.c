/* @k10d dbg_lcd_console_putc @ 0x10485dd8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   This function is a one-line wrapper that calls dbg_lcd_console_draw_glyph and returns
 *   immediately. It has no local variables, no arguments, and no other side effects. The
 *   role of the callee is unknown, so the wrapper's specific purpose cannot be determined
 *   beyond forwarding the call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dbg_lcd_console_putc(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)

{
  dbg_lcd_console_draw_glyph(param_x0, param_x1, param_x2);
  return;
}
