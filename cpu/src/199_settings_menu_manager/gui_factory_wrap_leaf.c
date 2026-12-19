/* @k10d gui_factory_wrap_leaf @ 0x10496128
 * name: verified (structural evidence: gui_leaf_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiLeaf: allocates the leaf, then attaches the drawable via
 *   vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_leaf(void *unused_desc, uint32_t drawable_ptr)
{
  int leaf_obj;

  leaf_obj = gui_leaf_new((cls_105b49ec *)0x0);
  gui_comp_vcall2((GuiComponent *)(void *)leaf_obj, 16, (int)drawable_ptr, 0);
  return leaf_obj;
}
