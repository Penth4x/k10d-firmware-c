/* @k10d gui_factory_build_numeric @ 0x10495cf2
 * name: verified (structural evidence: two-step wrapper: new_numeric_drawable -> wrap_numeric)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a numeric component: creates the drawable, then wraps it in a GuiNumeric.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_build_numeric(void *desc, int r5_in, uint32_t r6_in, uint32_t r7_in,
                              uint8_t min_digits, char max_digits)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_numeric_drawable(desc, r5_in, r6_in, r7_in, min_digits, max_digits);
  drawable_ret = gui_factory_wrap_numeric(desc, drawable_ret);
  return drawable_ret;
}
