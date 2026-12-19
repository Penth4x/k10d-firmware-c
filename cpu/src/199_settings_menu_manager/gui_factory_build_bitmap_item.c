/* @k10d gui_factory_build_bitmap_item @ 0x10495b9c
 * name: verified (structural evidence: two-step wrapper: new_bitmap_drawable -> wrap_item)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a bitmap item component: creates the drawable, then wraps it in a GuiItem.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_bitmap_item(void *desc, int r5_in, uint32_t r6_in, uint32_t r7_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_bitmap_drawable(desc, r5_in, r6_in, r7_in);
  drawable_ret = gui_factory_wrap_item(desc, drawable_ret);
  return drawable_ret;
}
