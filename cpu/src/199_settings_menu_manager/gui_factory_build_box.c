/* @k10d gui_factory_build_box @ 0x10495bec
 * name: verified (structural evidence: two-step wrapper: new_box_drawable -> wrap_box)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a box component: creates the drawable, then wraps it in a GuiBox.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_box(void *desc, int r5_in, uint32_t r6_in, uint32_t r7_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_box_drawable(desc, r5_in, r6_in, r7_in);
  drawable_ret = gui_factory_wrap_box(desc, drawable_ret);
  return drawable_ret;
}
