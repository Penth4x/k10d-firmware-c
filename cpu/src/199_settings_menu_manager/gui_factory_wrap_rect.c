/* @k10d gui_factory_wrap_rect @ 0x104961be
 * name: verified (structural evidence: gui_rect_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiRect: allocates the rect, then attaches the drawable via
 *   vtable slot 16.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_wrap_rect(void *unused_desc, uint32_t drawable_ptr)
{
  int rect_obj;

  rect_obj = gui_rect_new((cls_105b4bbc *)0x0);
  gui_comp_vcall2((GuiComponent *)(void *)rect_obj, 16, (int)drawable_ptr, 0);
  return rect_obj;
}
