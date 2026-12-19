/* @k10d gui_factory_build_rect @ 0x10495c06
 * name: verified (structural evidence: two-step wrapper: new_rect_drawable -> wrap_rect)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a rect component: creates the drawable, then wraps it in a GuiRect.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_rect(void *desc, uint32_t r5_in, uint32_t r6_in, uint32_t r7_in,
                           ushort width, ushort height)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_rect_drawable(desc, r5_in, r6_in, r7_in, width, height);
  drawable_ret = gui_factory_wrap_rect(desc, drawable_ret);
  return drawable_ret;
}
