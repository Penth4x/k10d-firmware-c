/* @k10d gui_factory_build_rounded_rect @ 0x10495c2e
 * name: verified (structural evidence: two-step wrapper: new_rounded_rect_drawable -> wrap_rounded_rect)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a rounded rect component: creates the drawable, then wraps it in a GuiRoundedRect.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_rounded_rect(void *desc, uint32_t r5_in, uint32_t r6_in, uint32_t r7_in,
                                   ushort width, ushort height)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_rounded_rect_drawable(desc, r5_in, r6_in, r7_in, width, height);
  drawable_ret = gui_factory_wrap_rounded_rect(desc, drawable_ret);
  return drawable_ret;
}
