/* @k10d gui_factory_build_icon_item @ 0x10495bc4
 * name: verified (structural evidence: two-step wrapper: new_icon_drawable -> wrap_item)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an icon item component: creates the drawable, then wraps it in a GuiItem.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_icon_item(void *desc, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_icon_drawable(desc, r5_in, arg3, arg4);
  drawable_ret = gui_factory_wrap_item(desc, drawable_ret);
  return drawable_ret;
}
