/* @k10d gui_factory_build_overlay_leaf @ 0x10495d48
 * name: verified (structural evidence: two-step wrapper: new_overlay_drawable -> wrap_overlay_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an overlay leaf component: creates the drawable, then wraps it in a GuiOverlayLeaf.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_overlay_leaf(void *desc, uint32_t r5_in, uint32_t r6_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_overlay_drawable(desc, r5_in, r6_in);
  drawable_ret = gui_factory_wrap_overlay_leaf(desc, drawable_ret);
  return drawable_ret;
}
