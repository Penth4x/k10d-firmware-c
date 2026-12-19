/* @k10d gui_factory_wrap_overlay_leaf @ 0x10496254
 * name: verified (structural evidence: cls_105b8bc4_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiOverlayLeaf: allocates the overlay leaf, then attaches the
 *   drawable via vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_overlay_leaf(void *unused_desc, uint32_t drawable_ptr)
{
  int overlay_obj;

  overlay_obj = (uintptr_t)(cls_105b8bc4_new((cls_105b8bc4 *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)overlay_obj, 16, (int)drawable_ptr, 0);
  return overlay_obj;
}
