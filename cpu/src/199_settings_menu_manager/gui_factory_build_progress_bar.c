/* @k10d gui_factory_build_progress_bar @ 0x10495d1a
 * name: verified (structural evidence: two-step wrapper: new_progress_drawable -> wrap_progress_bar)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a progress bar component: creates the drawable, then wraps it in a GuiProgressBar.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_progress_bar(void *desc, uint16_t r5_in, int r6_in, int r7_in,
                                   uint16_t width, uint16_t height)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_progress_drawable(desc, r5_in, r6_in, r7_in, width, height);
  drawable_ret = gui_factory_wrap_progress_bar(desc, drawable_ret);
  return drawable_ret;
}
