/* @k10d gui_factory_wrap_sprite_leaf @ 0x104962b8
 * name: verified (structural evidence: cls_105b8a9c_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiSpriteLeaf: allocates the sprite leaf, then attaches the
 *   drawable via vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_sprite_leaf(void *unused_desc, uint32_t drawable_ptr)
{
  int sprite_obj;

  sprite_obj = (int)cls_105b8a9c_new((cls_105b8a9c *)0x0);
  gui_comp_vcall2((GuiComponent *)(void *)sprite_obj, 16, (int)drawable_ptr, 0);
  return sprite_obj;
}
