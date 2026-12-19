/* @k10d gui_factory_build_bitmap_leaf @ 0x10495bb0
 * name: verified (structural evidence: two-step wrapper: new_bitmap_drawable -> wrap_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a bitmap leaf component: creates the drawable, then wraps it in a GuiLeaf.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_bitmap_leaf(void *desc, int r5_in, uint32_t r6_in, uint32_t r7_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_bitmap_drawable(desc, r5_in, r6_in, r7_in);
  drawable_ret = gui_factory_wrap_leaf(desc, drawable_ret);
  return drawable_ret;
}
