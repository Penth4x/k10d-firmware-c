/* @k10d gui_factory_build_sprite_leaf @ 0x10495db2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helpers in sequence, passing the first result as the second argument to the
 *   next.
 * summary:
 *   Takes param_1 plus three additional register arguments (r5-r7) and calls
 *   gui_factory_new_bitmap_drawable with all four. The return value is then passed as the
 *   second argument to gui_factory_wrap_sprite_leaf along with the original param_1,
 *   and that result is returned. Both callees are unnamed, so the specific subsystem role
 *   cannot be determined from this wrapper alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* r5..r7 are the caller's arguments, forwarded to the first helper (qemu FRN_ARITY: arity 4). */
int gui_factory_build_sprite_leaf(void *obj, int param_2, uint32_t param_3, uint32_t param_4)

{
  int first_alloc_ret;

  first_alloc_ret = gui_factory_new_bitmap_drawable(obj, param_2, param_3, param_4);
  return gui_factory_wrap_sprite_leaf(obj, first_alloc_ret);
}
