/* @k10d gui_factory_build_text_left @ 0x10495d62
 * name: verified (structural evidence: two-step wrapper: new_text_left_drawable -> wrap_text)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a left-aligned text component: creates the drawable, then wraps it in a GuiText.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_text_left(void *desc, int r5_in, uint32_t r6_in, uint32_t r7_in, ushort style)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_text_left_drawable(desc, r5_in, r6_in, r7_in, style);
  drawable_ret = gui_factory_wrap_text(desc, drawable_ret);
  return drawable_ret;
}
