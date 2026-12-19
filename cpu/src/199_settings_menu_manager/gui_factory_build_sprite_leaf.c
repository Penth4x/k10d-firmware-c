/* @k10d gui_factory_build_sprite_leaf @ 0x10495db2
 * name: verified (structural evidence: two-step wrapper: new_bitmap_drawable -> wrap_sprite_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a sprite leaf component: creates the drawable, then wraps it in a GuiSpriteLeaf.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* r5..r7 are the caller's arguments, forwarded to the first helper (qemu FRN_ARITY: arity 4). */
int gui_factory_build_sprite_leaf(void *desc, int sprite_id, uint32_t arg3, uint32_t arg4)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_bitmap_drawable(desc, sprite_id, arg3, arg4);
  return gui_factory_wrap_sprite_leaf(desc, drawable_ret);
}
