/* @k10d gui_factory_build_icon_leaf @ 0x10495bd8
 * name: verified (structural evidence: two-step wrapper: new_icon_drawable -> wrap_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an icon leaf component: creates the drawable, then wraps it in a GuiLeaf.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_icon_leaf(void *desc, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_icon_drawable(desc, r5_in, arg3, arg4);
  drawable_ret = gui_factory_wrap_leaf(desc, drawable_ret);
  return drawable_ret;
}
